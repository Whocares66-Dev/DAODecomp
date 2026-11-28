#pragma once

#include "Renderer/FrameBufferInstruction.h"

class RenderTargetObj
{
  public:
    char pad0[0x28];
    bool ready;
    char pad1[0x54 - 0x29];
    int handle;
};

namespace Renderer
{

class FBICopyTargetToTarget : public FrameBufferInstruction
{
  public:
    FBICopyTargetToTarget(RenderTargetObj *s, RenderTargetObj *d, int f);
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
    RenderTargetObj *src;
    RenderTargetObj *dst;
    int param;
};
} // namespace Renderer
