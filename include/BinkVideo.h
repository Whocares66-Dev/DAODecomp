#pragma once
// BinkVideo: free functions (no this, no vftable, no RTTI; cdecl) that make and
// draw the planar textures of a decoded Bink frame (Y, Cr, Cb and A planes)
// through the graphics driver. Signatures from the matched definitions
// (src/*/0x004D68D0..0x004D7540); the statics are
// BinkVideo::s_alphaPs*/s_noAlphaPs* (0x00C2C04C..0x00C2C06C).
#include "BINK.h"

namespace Graphics
{
class GraphicsDriver;
class Texture2D;
} // namespace Graphics

namespace BinkVideo
{
// DrawFrame binds these four textures to the Y, cR, cB and A shader parameters.
struct FrameTextures
{
    Graphics::Texture2D *y;
    Graphics::Texture2D *cr;
    Graphics::Texture2D *cb;
    Graphics::Texture2D *alpha;
};

struct FrameBuffers
{
    FrameTextures textures[BINKMAXFRAMEBUFFERS];
    BINKFRAMEBUFFERS info;
};

void DestroyPlaneTextures(Graphics::GraphicsDriver *driver, FrameBuffers *frameBuffers); // 0x004D68D0
int CreatePlaneTextures(Graphics::GraphicsDriver *device, FrameBuffers *frameBuffers);   // 0x004D6960
void LockPlaneTextures(FrameBuffers *frameBuffers);                                      // 0x004D6A50
void UnlockPlaneTextures(FrameBuffers *frameBuffers, BINK *bink);                        // 0x004D6BD0
void DrawFrame(Graphics::GraphicsDriver *dev, FrameBuffers *frame, int width, int height, float x, float y,
               float scaleX, float scaleY,
               float alpha);                                 // 0x004D6C50
void ReleaseDrawResources(Graphics::GraphicsDriver *driver); // 0x004D74F0
void CreateDrawResources(Graphics::GraphicsDriver *device, unsigned int width,
                         unsigned int height) throw(); // 0x004D7540
} // namespace BinkVideo
