#pragma once
#include "Renderer/FrameBufferInstruction.h"
namespace Graphics { class MaterialSemantic; }

namespace Renderer
{
class FBIRunSemantic : public FrameBufferInstruction
{
  public:
    virtual void Execute(); // override slot 1, matched, 0x0045D890
    FBIRunSemantic(void *filter, Graphics::MaterialSemantic *semantic, void *target);
    Graphics::MaterialSemantic *semantic;
    void *filter;
    void *target;
};
} // namespace Renderer
