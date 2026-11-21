#pragma once

namespace Renderer {
class FrameBufferInstruction {
public:
    FrameBufferInstruction() : unk4(0), unk8(8) {}
    virtual ~FrameBufferInstruction() {}
    virtual void Execute() = 0;
    virtual void Refresh();
    unsigned char unk4;
    int unk8;
};
}

namespace Renderer {
class FBICopyBackbufferToTarget : public Renderer::FrameBufferInstruction {
public:
    virtual void Execute();  // override slot 1, matched, 0x0045D7B0
    FBICopyBackbufferToTarget(void* target);
    void* unkC;
};
}
