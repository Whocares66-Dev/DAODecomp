#pragma once

namespace Renderer {
class FrameBufferInstruction {
public:
    FrameBufferInstruction() { unk4 = 0; unk8 = 0xb; }
    virtual ~FrameBufferInstruction();
    virtual void Execute() = 0;
    virtual void Refresh();
    unsigned char unk4;
    int unk8;
};
}

namespace Renderer {
class FBIRunSemantic : public Renderer::FrameBufferInstruction {
public:
    virtual void Execute();  // override slot 1, matched, 0x0045D890
    FBIRunSemantic(void* filter, void* semantic, void* target);
    void* semantic;
    void* filter;
    void* target;
};
}
