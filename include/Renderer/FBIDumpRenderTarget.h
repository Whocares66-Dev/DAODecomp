#pragma once

#include "Renderer/FrameBufferInstruction.h"
#include "ECBase/ECString.h"

namespace Renderer
{
class FBRenderTargetResource;

class FBIDumpRenderTarget : public FrameBufferInstruction
{
  public:
    FBIDumpRenderTarget(FBRenderTargetResource *target, ECBase::ECString *path);
    virtual ~FBIDumpRenderTarget();
    virtual void Execute();
    FBRenderTargetResource *target;
    ECBase::ECString name;
};
} // namespace Renderer
