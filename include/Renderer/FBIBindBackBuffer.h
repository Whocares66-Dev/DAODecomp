#pragma once

#define _purecall Execute
#include "Renderer/FrameBufferInstruction.h"
#undef _purecall

namespace Renderer {
class ViewDevice;
class FBIBindBackBuffer : public Renderer::FrameBufferInstruction {
public:
    virtual void Execute();  // override slot 1, matched, 0x0045E9D0
    virtual void Refresh();  // override slot 2, matched, 0x0045EB20
    FBIBindBackBuffer(int viewportMode);
    char pad_c;
    unsigned char field_0xD;
    char pad_e[2];
    ViewDevice* field_0x10;
};
}
