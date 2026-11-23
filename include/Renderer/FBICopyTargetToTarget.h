#pragma once

// Preserve the local base constructor and the established name of slot 1
// while using the verified base declaration and layout.
#pragma push_macro("FrameBufferInstruction")
#undef FrameBufferInstruction
#define _purecall Execute
#define enabled enabled; FrameBufferInstruction() { enabled = false; unk8 = 7; } typedef unsigned char AdoptionEnabledType
#include "Renderer/FrameBufferInstruction.h"
#undef enabled
#undef _purecall

class RenderTargetObj {
public:
    char pad0[0x28];
    bool ready;
    char pad1[0x54 - 0x29];
    int handle;
};

namespace Renderer {
inline FrameBufferInstruction::~FrameBufferInstruction() {}

class FBICopyTargetToTarget : public FrameBufferInstruction {
public:
    FBICopyTargetToTarget(RenderTargetObj* s, RenderTargetObj* d, int f);
    virtual ~FBICopyTargetToTarget() {}
    __if_exists(FrameBufferInstruction::Execute) {
        virtual void Execute();
    }
    __if_exists(FrameBufferInstruction::_purecall) {
        void Execute();
        virtual void _purecall() { Execute(); }
    }
    virtual void Refresh();
    RenderTargetObj* src;
    RenderTargetObj* dst;
    int param;
};
}
#pragma pop_macro("FrameBufferInstruction")
