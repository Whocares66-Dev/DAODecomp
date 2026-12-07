#pragma once

#include "Renderer/FrameBufferInstruction.h"

namespace Renderer
{
class FBRenderTargetResource;

class FBICopyTargetToTarget : public FrameBufferInstruction
{
  public:
    FBICopyTargetToTarget(FBRenderTargetResource *s, FBRenderTargetResource *d, int f);
    virtual ~FBICopyTargetToTarget()
    {
    }
    __if_exists(FrameBufferInstruction::Execute)
    {
        virtual void Execute();
    }
    __if_exists(FrameBufferInstruction::_purecall)
    {
        void Execute();
        virtual void _purecall()
        {
            Execute();
        }
    }
    virtual void Refresh();
    FBRenderTargetResource *src;
    FBRenderTargetResource *dst;
    int param;
};
} // namespace Renderer
