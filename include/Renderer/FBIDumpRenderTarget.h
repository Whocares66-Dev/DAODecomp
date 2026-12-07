#pragma once

#include "Renderer/FrameBufferInstruction.h"
#include "ECBase/ECString.h"

namespace Renderer
{

class FBIDumpRenderTarget : public FrameBufferInstruction
{
  public:
    FBIDumpRenderTarget(char *target, ECBase::ECString *path);
    virtual ~FBIDumpRenderTarget();
    virtual void Execute();
    char * target;
    ECBase::ECString name;
};
} // namespace Renderer
