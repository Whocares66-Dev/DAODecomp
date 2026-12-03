#pragma once
#include "Renderer/FrameBufferInstruction.h"

namespace Renderer
{
class FBICopyBackbufferToTarget : public FrameBufferInstruction
{
  public:
    virtual void Execute(); // override slot 1, matched, 0x0045D7B0
    FBICopyBackbufferToTarget(void *target);
    void *target;
};
} // namespace Renderer
