#pragma once
// BinkVideo: free functions (no this, no vftable, no RTTI; cdecl) that make and
// draw the planar textures of a decoded Bink frame (Y, Cr, Cb and A planes)
// through the graphics driver. Signatures from the matched definitions
// (src/*/0x004D68D0..0x004D7540); the statics are
// BinkVideo::s_alphaPs*/s_noAlphaPs* (0x00C2C04C..0x00C2C06C).
#include "BINK.h"
#include <stddef.h>

namespace Graphics
{
class GraphicsDriver;
class Texture2D;
} // namespace Graphics

namespace BinkVideo
{
struct FrameBuffers
{
    Graphics::Texture2D *textures[8];
    BINKFRAMEBUFFERS info;
};

typedef char FrameBuffers_off_info[offsetof(FrameBuffers, info) == 0x20 ? 1 : -1];
typedef char FrameBuffers_size[sizeof(FrameBuffers) == 0x98 ? 1 : -1];

void DestroyPlaneTextures(Graphics::GraphicsDriver *driver,
                          Graphics::Texture2D **frameBuffers); // 0x004D68D0
int CreatePlaneTextures(Graphics::GraphicsDriver *device,
                        void *frameBuffers);              // 0x004D6960
void LockPlaneTextures(FrameBuffers *bink);               // 0x004D6A50
void UnlockPlaneTextures(FrameBuffers *frameBuffers, void *bink); // 0x004D6BD0
void DrawFrame(Graphics::GraphicsDriver *dev, FrameBuffers *frame, int b, int c, float f1, float f2, float f3, float f4,
               float f5);                                    // 0x004D6C50
void ReleaseDrawResources(Graphics::GraphicsDriver *driver); // 0x004D74F0
void CreateDrawResources(Graphics::GraphicsDriver *device, unsigned int width,
                         unsigned int height) throw(); // 0x004D7540
} // namespace BinkVideo
