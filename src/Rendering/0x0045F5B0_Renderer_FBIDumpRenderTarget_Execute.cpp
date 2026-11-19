namespace Renderer {
class FrameBufferInstruction {
public:
    virtual ~FrameBufferInstruction() {}
    virtual void Execute() = 0;
    virtual void Refresh();
};

struct DumpQuad {
    int a, b, c, d;
};

class DumpDevice {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void* buf, int two, DumpQuad q, int zero);
};

class FBIDumpRenderTarget : public FrameBufferInstruction {
public:
    virtual ~FBIDumpRenderTarget();
    virtual void Execute();
    char unk4;
    int unk8;
    FBIDumpRenderTarget* unkC;   // +0xc: holds a device at +0x54
    int unk10;
    int unk14[4];                // inline buffer / heap pointer at +0x14
    int unk24;
    unsigned unk28;              // capacity
};
}

// FUNCTION: 0x0045F5B0
void Renderer::FBIDumpRenderTarget::Execute()
{
    if (this->unk4 != 0) {
        Renderer::DumpDevice* dev = *(Renderer::DumpDevice**)((char*)this->unkC + 0x54);
        Renderer::DumpQuad q;
        q.a = 0;
        q.b = 0;
        q.c = 0;
        q.d = 0;
        void* buf;
        if (this->unk28 >= 8) {
            buf = (void*)this->unk14[0];
        } else {
            buf = (void*)&this->unk14[0];
        }
        dev->Slot5(buf, 2, q, 0);
    }
}
