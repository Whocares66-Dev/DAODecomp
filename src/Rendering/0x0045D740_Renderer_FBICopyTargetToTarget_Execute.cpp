// Candidate for 0x0045D740 Renderer::FBICopyTargetToTarget::Execute.

class GraphicsDriver {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void DrawTargetCopy(int a, int b, int c, int d, int e);
};

namespace Graphics {
GraphicsDriver* __cdecl GetCurrentDriver();
}

class RenderTargetObj {
public:
    char pad0[0x54];
    int handle;
};

namespace Renderer {

class FBICopyTargetToTarget {
public:
    void Execute();
    char pad0[4];
    bool enabled;       // +0x04
    char pad1[7];
    RenderTargetObj* src; // +0x0C
    RenderTargetObj* dst; // +0x10
    int param;            // +0x14
};

}

// FUNCTION: 0x0045D740
void Renderer::FBICopyTargetToTarget::Execute()
{
    if (this->enabled) {
        GraphicsDriver* drv = Graphics::GetCurrentDriver();
        drv->DrawTargetCopy(this->src->handle, this->dst->handle, 0, 0, this->param);
    }
}
