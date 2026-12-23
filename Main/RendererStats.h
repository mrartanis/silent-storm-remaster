#pragma once
// Renderer memory and load counters for diagnostics; no graphics headers, so
// any translation unit can include it.
#include <cstdint>

namespace NGfx {
struct BgfxTextureCopyStats { uint64_t heldBytes, releasedBytes; unsigned lockedAfterRelease; };
BgfxTextureCopyStats TextureCopyStats();
// Transient geometry ring use as reported by bgfx, in bytes, and the number of
// game draws that went through the ring instead of cached GPU buffers.
struct BgfxTransientStats { uint32_t vbUsed, ibUsed, vbPeak, ibPeak, vbLimit, ibLimit; uint64_t draws; };
BgfxTransientStats TransientStats();
// Per-frame renderer load: game draws submitted, uniform bytes handed to bgfx
// and texture/buffer bytes uploaded. Current is the last presented frame.
struct BgfxFrameLoad { uint64_t draws, uniformBytes, uploadBytes, splits; };
// avgFrameMs/maxFrameMs cover presents since the previous call.
struct BgfxFrameLoadStats { BgfxFrameLoad last, peak; uint64_t frames, totalSplits; double avgFrameMs, maxFrameMs; };
BgfxFrameLoadStats FrameLoadStats();
} // namespace NGfx
