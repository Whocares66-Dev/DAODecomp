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

class FrameBufferEffects {
public:
    static void DrawFilterQuad(void* a, void* b);
};

class FBIRunSemantic : public FrameBufferInstruction {
public:
    FBIRunSemantic(void* filter, void* semantic, void* target);
    virtual void Execute();
    void* semantic;
    void* filter;
    void* target;
};

class FBITargetSub {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
};

class FBITarget {
public:
    int pad0[0x15];
    FBITargetSub* sub;
};

}

// FUNCTION: 0x0045D890
void Renderer::FBIRunSemantic::Execute()
{
    if (this->unk4 != 0) {
        Renderer::FrameBufferEffects::DrawFilterQuad(this->filter, this->semantic);
        Renderer::FBITarget* t = (Renderer::FBITarget*)this->target;
        if (t != 0) {
            t->sub->Slot6();
        }
    }
}
