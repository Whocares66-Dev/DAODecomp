#pragma once
#include "Renderer/FrameBufferInstruction.h"
namespace Graphics { class MaterialSemantic; }
namespace Renderer { class FBRenderTargetResource; class FrameBufferFilter; }

namespace Renderer
{
class FBIRunSemantic : public FrameBufferInstruction
{
  public:
    virtual void Execute(); // override slot 1, matched, 0x0045D890
    FBIRunSemantic(FrameBufferFilter *filter, Graphics::MaterialSemantic *semantic, FBRenderTargetResource *target);
    Graphics::MaterialSemantic *semantic;
    FrameBufferFilter *filter;
    FBRenderTargetResource *target;
};
} // namespace Renderer
