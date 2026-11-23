#pragma once
#include "Renderer/FrameBufferInstruction.h"

class RenderTargetObj {
public:
    char pad0[0x28];
    bool ready;
    char pad1[0x54 - 0x29];
    int handle;
};

namespace Renderer {


class FBICopyTargetToTarget : public FrameBufferInstruction {
public:
    FBICopyTargetToTarget(RenderTargetObj* s, RenderTargetObj* d, int f);
    virtual ~FBICopyTargetToTarget() {}
    virtual void Execute();
    virtual void Refresh();
    RenderTargetObj* src;
    RenderTargetObj* dst;
    int param;
};
}


