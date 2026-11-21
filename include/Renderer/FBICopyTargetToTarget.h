#pragma once

class RenderTargetObj {
public:
    char pad0[0x28];
    bool ready;
    char pad1[0x54 - 0x29];
    int handle;
};

namespace Renderer {
class FrameBufferInstruction {
public:
    FrameBufferInstruction() { enabled = false; unk8 = 7; }
    virtual ~FrameBufferInstruction() {}
    virtual void Execute();
    virtual void Refresh();
    bool enabled;
    char pad1[3];
    int unk8;
};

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


