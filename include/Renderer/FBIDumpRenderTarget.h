#pragma once

#include "Renderer/FrameBufferInstruction.h"
#include "ECBase/ECString.h"

namespace Renderer
{

class FBIDumpRenderTarget : public FrameBufferInstruction
{
  public:
    FBIDumpRenderTarget(void *target, void *path);
    virtual ~FBIDumpRenderTarget();
    virtual void Execute();
    int target;
    ECBase::ECString name;
};
} // namespace Renderer
