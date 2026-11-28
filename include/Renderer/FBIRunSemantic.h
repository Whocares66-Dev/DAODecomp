#pragma once
#include "Renderer/FrameBufferInstruction.h"

namespace Renderer
{
class FBIRunSemantic : public Renderer::FrameBufferInstruction
{
  public:
    virtual void Execute(); // override slot 1, matched, 0x0045D890
    FBIRunSemantic(void *filter, void *semantic, void *target);
    void *semantic;
    void *filter;
    void *target;
};
} // namespace Renderer
