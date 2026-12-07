#pragma once
#include "Renderer/FrameBufferInstruction.h"

namespace Renderer
{
class FBRenderTargetResource;
class FBICopyBackbufferToTarget : public FrameBufferInstruction
{
  public:
    virtual void Execute(); // override slot 1, matched, 0x0045D7B0
    FBICopyBackbufferToTarget(FBRenderTargetResource *target);
    FBRenderTargetResource *target;
};
} // namespace Renderer
