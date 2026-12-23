#include "NativeMusicPlayer.h"
#include "FFmpegDecoder.h"
#include <miniaudio.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <mutex>
#include <thread>
#include <vector>

namespace S2Media {

namespace {

// Tracks are streamed: a worker thread decodes ahead into this ring and the
// mixer drains it, so a track costs a fixed ~0.4 MB instead of its full PCM.
constexpr std::size_t kRingFrames = 32768;
constexpr std::size_t kPrefillFrames = 8192;

struct MusicStream {
  ma_data_source_base base{};  // must stay first: miniaudio casts to it
  std::string path;
  FFmpegDecoder decoder;
  ma_uint32 sampleRate = 0;
  bool loop = false;
  bool blocking = false;  // offline mixing waits for data instead of padding

  std::mutex mutex;
  std::condition_variable wake;    // worker: space, seek or quit
  std::condition_variable filled;  // blocking reader and prefill: data or end
  std::vector<float> ring = std::vector<float>(kRingFrames * 2);
  std::size_t head = 0, count = 0;
  unsigned generation = 0;  // bumped by seeks; stale decoded audio is dropped
  bool seekPending = false;
  ma_uint64 seekTarget = 0;
  bool ended = false, quit = false;
  ma_uint64 length = 0;  // exact once the worker has reached the end
  ma_uint64 estimatedLength = 0;  // container duration; fixed at Play
  bool lengthExact = false;
  std::atomic<ma_uint64> cursor{0};
  std::thread worker;

  // Worker-only decode state.
  AudioFrame frame;
  std::size_t frameOffset = 0;  // frames of `frame` already queued
  ma_uint64 decodeFrame = 0;    // track position of the next queued frame
  ma_uint64 skipUntil = 0;      // drop decoded audio before this position

  ~MusicStream()
  {
    {
      std::lock_guard<std::mutex> lock(mutex);
      quit = true;
    }
    wake.notify_all();
    filled.notify_all();
    if (worker.joinable()) worker.join();
    ma_data_source_uninit(&base);
  }

  ma_uint64 FrameAt(std::int64_t timeMs) const
  {
    return timeMs <= 0 ? 0 : static_cast<ma_uint64>(timeMs) * sampleRate / 1000;
  }

  // Positions the decoder so the next queued sample is `target`. Container
  // timestamps after a seek can be off by hundreds of samples, so the track
  // is reopened and decoded up to the target instead.
  bool Reposition(ma_uint64 target)
  {
    frame.samples.clear();
    frameOffset = 0;
    decodeFrame = 0;
    skipUntil = target;
    return decoder.Open(path, StreamType::Audio);
  }

  // Decodes the next frame and drops audio before `skipUntil`.
  bool Decode()
  {
    for (;;) {
      if (!decoder.NextAudio(&frame)) return false;
      if (frame.sampleRate != static_cast<int>(sampleRate) || frame.channels != 2)
        return false;
      const ma_uint64 frames = frame.samples.size() / 2;
      frameOffset = 0;
      if (decodeFrame + frames <= skipUntil) {
        decodeFrame += frames;
        continue;
      }
      if (decodeFrame < skipUntil) {
        frameOffset = static_cast<std::size_t>(skipUntil - decodeFrame);
        decodeFrame = skipUntil;
      }
      skipUntil = 0;
      return true;
    }
  }

  void Run()
  {
    std::unique_lock<std::mutex> lock(mutex);
    for (;;) {
      wake.wait(lock, [&] {
        return quit || seekPending || (!ended && count < kRingFrames);
      });
      if (quit) return;
      const unsigned current = generation;
      bool ok = true;
      if (seekPending) {
        const ma_uint64 target = seekTarget;
        seekPending = false;
        lock.unlock();
        ok = Reposition(target);
        lock.lock();
        if (generation != current) continue;
        if (!ok) {
          ended = true;
          filled.notify_all();
          continue;
        }
      }
      if (frameOffset * 2 >= frame.samples.size()) {
        lock.unlock();
        ok = Decode();
        bool restarted = false;
        if (!ok && loop) {
          // Loop inside the stream so the seam needs no mixer-side seek.
          const ma_uint64 end = decodeFrame;
          ok = Reposition(0) && Decode();
          restarted = ok;
          lock.lock();
          if (generation == current && restarted) {
            length = end;
            lengthExact = true;
          }
        } else {
          lock.lock();
          if (generation == current && !ok) {
            length = decodeFrame;
            lengthExact = true;
          }
        }
        if (generation != current) continue;
        if (!ok) {
          ended = true;
          filled.notify_all();
          continue;
        }
      }
      const std::size_t available = frame.samples.size() / 2 - frameOffset;
      const std::size_t n = std::min(available, kRingFrames - count);
      const std::size_t tail = (head + count) % kRingFrames;
      const std::size_t first = std::min(n, kRingFrames - tail);
      const float* source = frame.samples.data() + frameOffset * 2;
      std::memcpy(ring.data() + tail * 2, source, first * 2 * sizeof(float));
      std::memcpy(ring.data(), source + first * 2, (n - first) * 2 * sizeof(float));
      count += n;
      frameOffset += n;
      decodeFrame += n;
      filled.notify_all();
    }
  }

  ma_result Read(float* out, ma_uint64 frameCount, ma_uint64* framesRead)
  {
    std::unique_lock<std::mutex> lock(mutex);
    if (blocking)
      filled.wait(lock, [&] {
        return quit || ended ||
               (!seekPending && count >= std::min<ma_uint64>(frameCount, kRingFrames));
      });
    const std::size_t n = static_cast<std::size_t>(
        std::min<ma_uint64>(count, frameCount));
    const std::size_t first = std::min(n, kRingFrames - head);
    std::memcpy(out, ring.data() + head * 2, first * 2 * sizeof(float));
    std::memcpy(out + first * 2, ring.data(), (n - first) * 2 * sizeof(float));
    head = (head + n) % kRingFrames;
    count -= n;
    ma_uint64 position = cursor.load() + n;
    if (loop && lengthExact && length && position >= length) position %= length;
    cursor.store(position);
    if (n) wake.notify_one();
    if (n == frameCount) {
      *framesRead = n;
      return MA_SUCCESS;
    }
    if (ended && !count && !seekPending) {
      *framesRead = n;
      return n ? MA_SUCCESS : MA_AT_END;
    }
    // Decoder underrun or pending seek: keep the stream alive with silence.
    std::memset(out + n * 2, 0, (frameCount - n) * 2 * sizeof(float));
    *framesRead = frameCount;
    return MA_SUCCESS;
  }

  void Seek(ma_uint64 target)
  {
    {
      std::lock_guard<std::mutex> lock(mutex);
      ++generation;
      head = count = 0;
      seekPending = true;
      seekTarget = target;
      ended = false;
      cursor.store(target);
    }
    wake.notify_all();
  }

  static MusicStream* From(ma_data_source* source)
  {
    return reinterpret_cast<MusicStream*>(source);
  }
  static ma_result OnRead(ma_data_source* source, void* out, ma_uint64 frameCount,
                          ma_uint64* framesRead)
  {
    return From(source)->Read(static_cast<float*>(out), frameCount, framesRead);
  }
  static ma_result OnSeek(ma_data_source* source, ma_uint64 frame)
  {
    From(source)->Seek(frame);
    return MA_SUCCESS;
  }
  static ma_result OnGetDataFormat(ma_data_source* source, ma_format* format,
                                   ma_uint32* channels, ma_uint32* sampleRate,
                                   ma_channel* channelMap, size_t channelMapCap)
  {
    *format = ma_format_f32;
    *channels = 2;
    *sampleRate = From(source)->sampleRate;
    if (channelMap)
      ma_channel_map_init_standard(ma_standard_channel_map_default, channelMap,
                                   channelMapCap, 2);
    return MA_SUCCESS;
  }
  static ma_result OnGetCursor(ma_data_source* source, ma_uint64* cursor)
  {
    *cursor = From(source)->cursor.load();
    return MA_SUCCESS;
  }
  static ma_result OnGetLength(ma_data_source* source, ma_uint64* length)
  {
    MusicStream* self = From(source);
    std::lock_guard<std::mutex> lock(self->mutex);
    if (self->lengthExact) {
      *length = self->length;
      return MA_SUCCESS;
    }
    *length = self->estimatedLength;
    return *length ? MA_SUCCESS : MA_NOT_IMPLEMENTED;
  }
};

const ma_data_source_vtable kStreamVtable = {
  &MusicStream::OnRead, &MusicStream::OnSeek, &MusicStream::OnGetDataFormat,
  &MusicStream::OnGetCursor, &MusicStream::OnGetLength, nullptr, 0
};

} // namespace

struct NativeMusicPlayer::Impl {
  ma_engine engine{};
  ma_sound sound{};
  std::unique_ptr<MusicStream> stream;
  int sampleRate = 0;
  bool initialized = false;
  bool soundReady = false;
  bool headless = false;
  bool paused = false;

  void Stop()
  {
    if (soundReady) {
      ma_sound_uninit(&sound);
      soundReady = false;
    }
    stream.reset();
    sampleRate = 0;
    paused = false;
  }

  ~Impl()
  {
    Stop();
    if (initialized) ma_engine_uninit(&engine);
  }
};

NativeMusicPlayer::NativeMusicPlayer(): impl(new Impl) {}
NativeMusicPlayer::~NativeMusicPlayer() = default;

bool NativeMusicPlayer::Init(bool headless)
{
  if (impl->initialized) return impl->headless == headless;
  ma_engine_config config = ma_engine_config_init();
  if (headless) {
    config.noDevice = MA_TRUE;
    config.channels = 2;
    config.sampleRate = 44100;
  }
  impl->initialized = ma_engine_init(&config, &impl->engine) == MA_SUCCESS;
  impl->headless = headless;
  return impl->initialized;
}

bool NativeMusicPlayer::Play(const std::string& path, bool loop,
                             std::int64_t startMs)
{
  if (!impl->initialized || startMs < 0) return false;
  Stop();
  std::unique_ptr<MusicStream> stream(new MusicStream);
  stream->path = path;
  stream->loop = loop;
  stream->blocking = impl->headless;
  if (!stream->decoder.Open(path, StreamType::Audio)) return false;
  // The first frame supplies the output rate; it is decoded again below so
  // all positioning goes through the same path.
  AudioFrame probe;
  if (!stream->decoder.NextAudio(&probe) || probe.channels != 2 ||
      probe.sampleRate <= 0)
    return false;
  stream->sampleRate = static_cast<ma_uint32>(probe.sampleRate);
  const std::int64_t durationMs = stream->decoder.DurationMs();
  if (durationMs > 0 && startMs >= durationMs) return false;
  stream->estimatedLength = stream->FrameAt(durationMs);
  const ma_uint64 firstFrame = stream->FrameAt(startMs);
  if (!stream->Reposition(firstFrame)) return false;
  stream->cursor.store(firstFrame);

  ma_data_source_config config = ma_data_source_config_init();
  config.vtable = &kStreamVtable;
  if (ma_data_source_init(&config, &stream->base) != MA_SUCCESS) return false;
  MusicStream* raw = stream.get();
  raw->worker = std::thread([raw] { raw->Run(); });
  {
    // Start with audio queued so playback does not open on an underrun.
    std::unique_lock<std::mutex> lock(raw->mutex);
    raw->filled.wait_for(lock, std::chrono::seconds(2), [&] {
      return raw->ended || raw->count >= kPrefillFrames;
    });
    if (raw->ended && !raw->count) return false;
  }
  impl->stream = std::move(stream);
  impl->sampleRate = static_cast<int>(raw->sampleRate);
  // Music and movie audio are plain stereo (FMOD FSOUND_2D), not 3D sources.
  if (ma_sound_init_from_data_source(&impl->engine, &raw->base,
                                     MA_SOUND_FLAG_NO_SPATIALIZATION,
                                     nullptr, &impl->sound) != MA_SUCCESS) {
    impl->Stop();
    return false;
  }
  impl->soundReady = true;
  return ma_sound_start(&impl->sound) == MA_SUCCESS;
}

void NativeMusicPlayer::Stop() { impl->Stop(); }

void NativeMusicPlayer::SetPaused(bool paused)
{
  if (!impl->soundReady || paused == impl->paused) return;
  if (paused) ma_sound_stop(&impl->sound);
  else ma_sound_start(&impl->sound);
  impl->paused = paused;
}

void NativeMusicPlayer::SetVolume(float volume)
{
  if (impl->soundReady) ma_sound_set_volume(&impl->sound,
      std::max(0.0f, std::min(1.0f, volume)));
}

bool NativeMusicPlayer::Seek(std::int64_t timeMs)
{
  if (!impl->soundReady || timeMs < 0) return false;
  const ma_uint64 frame = static_cast<ma_uint64>(timeMs) * impl->sampleRate / 1000;
  return ma_sound_seek_to_pcm_frame(&impl->sound, frame) == MA_SUCCESS;
}

bool NativeMusicPlayer::IsPlaying() const
{
  return impl->soundReady && !impl->paused &&
         ma_sound_is_playing(&impl->sound) == MA_TRUE;
}

std::int64_t NativeMusicPlayer::TimeMs() const
{
  if (!impl->soundReady || !impl->sampleRate) return -1;
  ma_uint64 cursor = 0;
  if (ma_sound_get_cursor_in_pcm_frames(&impl->sound, &cursor) != MA_SUCCESS)
    return -1;
  return static_cast<std::int64_t>(cursor * 1000 / impl->sampleRate);
}

bool NativeMusicPlayer::RenderForTest(float* stereoSamples,
                                      std::size_t frameCount)
{
  if (!impl->initialized || !impl->headless || !stereoSamples) return false;
  return ma_engine_read_pcm_frames(&impl->engine, stereoSamples,
           static_cast<ma_uint64>(frameCount), nullptr) == MA_SUCCESS;
}

} // namespace S2Media
