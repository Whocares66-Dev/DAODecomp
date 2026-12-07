#pragma once
#include "Renderer/FrameBufferInstruction.h"
#include <windows.h>

namespace Graphics
{
class IViewport;
}

namespace Renderer
{
class FBRenderTargetResource;

// Binds a frame-buffer render target (or the null target) to a slot, and optionally a viewport scaled to the
// main target.
class FBIBindTarget : public FrameBufferInstruction
{
  public:
    unsigned slot;                   // +0x0C
    FBRenderTargetResource *target;  // +0x10
    bool scaleViewport;              // +0x14
    Graphics::IViewport *viewport;   // +0x18
    FBIBindTarget(FBRenderTargetResource *, int, int);
    virtual ~FBIBindTarget();
    virtual void Execute();
    virtual void Refresh();
};
} // namespace Renderer
