#pragma once

#include "Renderer/FrameBufferInstruction.h"

namespace Graphics
{
class IViewport;
}
namespace Renderer
{

class FBIBindBackBuffer : public FrameBufferInstruction
{
  public:
    virtual void Execute(); // override slot 1, matched, 0x0045E9D0
    virtual void Refresh(); // override slot 2, matched, 0x0045EB20
    FBIBindBackBuffer(int viewportMode);
    char pad_c;
    unsigned char field_0xD;
    char pad_e[2];
    Graphics::IViewport *field_0x10;
};
} // namespace Renderer
