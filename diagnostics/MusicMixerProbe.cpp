#include "../Media/FFmpegDecoder.h"
#include "../Media/NativeMusicPlayer.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>

namespace {

float LargestDifference(const float* a, const float* b, std::size_t count)
{
  float largest = 0.0f;
  for (std::size_t i = 0; i < count; ++i)
    largest = std::max(largest, std::fabs(a[i] - b[i]));
  return largest;
}

// Reference PCM decoded straight from FFmpeg, without the streaming player.
bool DecodeAll(const char* path, std::vector<float>* pcm)
{
  S2Media::FFmpegDecoder decoder;
  S2Media::AudioFrame frame;
  if (!decoder.Open(path, S2Media::StreamType::Audio)) return false;
  while (decoder.NextAudio(&frame))
    pcm->insert(pcm->end(), frame.samples.begin(), frame.samples.end());
  return !pcm->empty();
}

// miniaudio's per-sound pitch resampler delays output by one frame, so
// played frame N + 1 carries source frame N.
bool Matches(const float* played, const float* expected, std::size_t frames,
             const char* what)
{
  const float difference = LargestDifference(played, expected, frames * 2);
  if (difference <= 0.0001f) return true;
  std::fprintf(stderr, "%s mismatch: %f\n", what, difference);
  return false;
}

// Playback started at an offset continues from that exact sample.
bool CheckStartOffset(const char* path, const std::vector<float>& pcm)
{
  constexpr std::size_t offset = 44100, frames = 4096;
  if (pcm.size() / 2 < offset + frames) return true;
  S2Media::NativeMusicPlayer late;
  std::vector<float> played(frames * 2);
  if (!late.Init(true) || !late.Play(path, false, 1000) ||
      !late.RenderForTest(played.data(), frames)) return false;
  return Matches(played.data() + 2, pcm.data() + offset * 2, frames - 1,
                 "start offset");
}

// A looped track plays through and continues from its first sample.
bool CheckLoopSeam(const char* path, const std::vector<float>& pcm)
{
  constexpr std::size_t after = 8192;
  const std::size_t length = pcm.size() / 2;
  S2Media::NativeMusicPlayer looped;
  std::vector<float> played((length + after) * 2);
  if (!looped.Init(true) || !looped.Play(path, true) ||
      !looped.RenderForTest(played.data(), length + after) ||
      !looped.IsPlaying()) {
    std::fprintf(stderr, "looped playback stopped\n");
    return false;
  }
  return Matches(played.data() + 2, pcm.data(), length - 1, "first pass") &&
         Matches(played.data() + (length + 1) * 2, pcm.data(), after - 1,
                 "loop seam");
}

} // namespace

int main(int argc, char** argv)
{
  if (argc != 2) {
    std::fprintf(stderr, "usage: MusicMixerProbe <original music file>\n");
    return 2;
  }
  S2Media::NativeMusicPlayer player;
  if (!player.Init(true) || !player.Play(argv[1])) {
    std::fprintf(stderr, "cannot initialize/decode music\n");
    return 1;
  }
  std::vector<float> samples(4096 * 2);
  if (!player.RenderForTest(samples.data(), 4096)) return 1;
  float peak = 0.0f;
  for (float sample : samples) peak = std::max(peak, std::fabs(sample));
  if (!(peak > 0.0001f)) return 1;
  const std::int64_t playedMs = player.TimeMs();
  player.SetPaused(true);
  std::vector<float> muted(samples.size());
  if (!player.RenderForTest(muted.data(), 4096)) return 1;
  float pausedPeak = 0.0f;
  for (float value : muted) pausedPeak = std::max(pausedPeak, std::fabs(value));
  if (pausedPeak > 0.000001f || player.TimeMs() != playedMs) {
    std::fprintf(stderr, "pause failed: peak=%f, cursor=%lld vs %lld\n",
        pausedPeak, static_cast<long long>(player.TimeMs()),
        static_cast<long long>(playedMs));
    return 1;
  }
  player.SetPaused(false);
  if (!player.Seek(0) || player.TimeMs() != 0) return 1;
  S2Media::NativeMusicPlayer halfVolumePlayer;
  if (!halfVolumePlayer.Init(true) || !halfVolumePlayer.Play(argv[1])) return 1;
  halfVolumePlayer.SetVolume(0.5f);
  std::vector<float> half(samples.size());
  if (!halfVolumePlayer.RenderForTest(half.data(), 4096)) return 1;
  float largestDifference = 0.0f;
  for (std::size_t i = 0; i < samples.size(); ++i)
    largestDifference = std::max(largestDifference,
        std::fabs(half[i] - samples[i] * 0.5f));
  if (largestDifference > 0.0001f) {
    std::fprintf(stderr, "seek/volume failed: max difference=%f\n",
                 largestDifference);
    return 1;
  }
  std::vector<float> pcm;
  if (!DecodeAll(argv[1], &pcm) || !CheckStartOffset(argv[1], pcm) ||
      !CheckLoopSeam(argv[1], pcm)) {
    std::fprintf(stderr, "streamed offset/loop check failed\n");
    return 1;
  }
  std::printf("miniaudio mixed audio, peak=%f, cursor=%lld ms; pause, seek, volume, offset and loop OK\n",
              peak, static_cast<long long>(playedMs));
  return 0;
}
