#include "TestSupport.h"
#if defined(S2_UPSTREAM_NATIVE_SFX)
#include "../../third_party/fmod/include/fmod.h"
#include "../../Media/FFmpegDecoder.h"
#include "../../FileIO/PortablePackageIndex.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

extern "C" int S2FmodRenderForTest(float* output, std::size_t frames);

namespace UpstreamTests
{
namespace
{
// Sound effects are cached as compact 16-bit PCM (one channel for mono
// sources). Playback must still match the decoded stereo stream the mixer
// used to receive, within 16-bit rounding.
void CompactSoundSamples(const char* resources)
{
    S2FileIO::PortablePackageIndex package;
    Require(package.Open(std::string(resources) + "/Sounds.res"), "Sounds.res did not open");
    Require(FSOUND_Init(44100, 32, 0) != 0, "headless FMOD did not start");
    int compared = 0, mono = 0, stereo = 0;
    std::size_t floatBytes = 0, compactBytes = 0;
    for (const auto& entry : package.Entries()) {
        std::vector<std::uint8_t> bytes;
        if (!package.Read(entry.first, &bytes) || bytes.empty()) continue;
        S2Media::FFmpegDecoder decoder;
        if (!decoder.OpenMemory(bytes.data(), bytes.size(), S2Media::StreamType::Audio)) continue;
        std::vector<float> reference;
        S2Media::AudioFrame frame;
        int rate = 0;
        while (decoder.NextAudio(&frame)) {
            rate = frame.sampleRate;
            reference.insert(reference.end(), frame.samples.begin(), frame.samples.end());
        }
        if (rate != 44100 || reference.size() < 4) continue;
        const std::size_t frames = reference.size() / 2;
        bool isMono = true;
        for (std::size_t i = 0; isMono && i < reference.size(); i += 2)
            isMono = reference[i] == reference[i + 1];
        (isMono ? mono : stereo) += 1;
        floatBytes += reference.size() * sizeof(float);
        compactBytes += frames * (isMono ? 1 : 2) * sizeof(std::int16_t);

        FSOUND_SAMPLE* sample = FSOUND_Sample_Load(FSOUND_UNMANAGED,
            reinterpret_cast<const char*>(bytes.data()), FSOUND_2D | FSOUND_LOADMEMORY, 0,
            static_cast<int>(bytes.size()));
        Require(sample != nullptr, "sound effect did not load");
        Require(FSOUND_Sample_GetLength(sample) == frames, "sound effect length changed");
        const int channel = FSOUND_PlaySoundEx(FSOUND_FREE, sample, nullptr, 0);
        Require(channel >= 0, "sound effect did not play");
        // The per-sound pitch resampler delays output by one frame, so the
        // last source frame never leaves the mixer before the sound ends.
        const std::size_t rendered = (std::min<std::size_t>)(frames - 1, 8192);
        std::vector<float> output((rendered + 1) * 2);
        Require(S2FmodRenderForTest(output.data(), rendered + 1) != 0, "mixer did not render");
        float largest = 0;
        for (std::size_t i = 0; i < rendered * 2; ++i) {
            const float expected = (std::max)(-1.0f, (std::min)(1.0f, reference[i]));
            largest = (std::max)(largest, std::fabs(output[i + 2] - expected));
        }
        if (largest > 1.0f / 32767) {
            std::fprintf(stderr, "sound %d differs by %g\n", entry.first, largest);
            Require(false, "compact sound effect changed the mixed output");
        }
        FSOUND_StopSound(channel);
        FSOUND_Sample_Free(sample);
        ++compared;
    }
    FSOUND_Close();
    std::printf("compared=%d mono=%d stereo=%d float_mb=%.1f compact_mb=%.1f\n", compared, mono,
        stereo, floatBytes / 1048576.0, compactBytes / 1048576.0);
    Require(compared >= 20 && mono > 0 && stereo > 0, "too few sound effects were checked");
}
} // namespace

S2_TEST(NativeCompactSoundSamples, Resources().HeadlessAudio())
{
    CompactSoundSamples(t.Resources());
}
} // namespace UpstreamTests
#endif
