#pragma once

#include "Renderer/FrameBufferInstruction.h"

namespace Renderer
{
class FBRenderTargetResource;

class FBICopyTargetToTarget : public FrameBufferInstruction
{
  public:
    FBICopyTargetToTarget(FBRenderTargetResource *source, FBRenderTargetResource *destination, int filter);
    virtual ~FBICopyTargetToTarget()
    {
    }
    virtual void Execute();
    virtual void Refresh();
    FBRenderTargetResource *src;
    FBRenderTargetResource *dst;
    int filterMode;
};
} // namespace Renderer
