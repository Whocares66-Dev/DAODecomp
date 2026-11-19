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

class FBICopyBackbufferToTarget : public FrameBufferInstruction {
public:
    FBICopyBackbufferToTarget(void* target);
    virtual void Execute();
    void* unkC;
};
}

// FUNCTION: 0x0045D780
Renderer::FBICopyBackbufferToTarget::FBICopyBackbufferToTarget(void* target)
{
    if (target != 0) {
        unkC = target;
        unk4 = 1;
    }
}
