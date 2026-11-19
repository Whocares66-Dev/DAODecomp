// Candidate for 0x0045E9D0 Renderer::FBIBindBackBuffer::Execute.

namespace Renderer {

void __cdecl BindMainRenderTarget(unsigned char flag);

namespace FrameBufferEffects {
extern float s_viewportScaleX;
extern float s_viewportScaleY;
extern int s_mainWidth;
extern int s_mainHeight;
}

class RenderTargetInner {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual float Slot7();
    virtual float Slot8();
};

class RenderTargetOuter {
public:
    virtual void Slot0();
    virtual unsigned int Slot1();
    virtual unsigned int Slot2();
    char pad[0x0c];
    RenderTargetInner* inner;
};

class ViewDevice {
public:
    virtual void Slot0();
    virtual void Slot1(int a, int b, int c, int d, float e, float f);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual ViewDevice* Slot7();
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
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68(void* p);
};

}

namespace D3DDriver {
class D3DGraphicsDriverManager {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual Renderer::ViewDevice* Slot7();
    static D3DGraphicsDriverManager* Get();
};
}

extern Renderer::RenderTargetOuter* g_mainRenderTarget;

namespace Renderer {

class FBIBindBackBuffer {
public:
    struct Data {
        char pad0[4];
        unsigned char field_0x4;
        char pad5[8];
        unsigned char field_0xD;
        char pad_e[2];
        ViewDevice* field_0x10;
    };
    Data FBIBindBackBuffer_data;
    void Execute();
};

}

// FUNCTION: 0x0045E9D0
void Renderer::FBIBindBackBuffer::Execute()
{
    if (this->FBIBindBackBuffer_data.field_0x4 == 0) {
        return;
    }
    Renderer::BindMainRenderTarget(this->FBIBindBackBuffer_data.field_0x10 == 0);
    if (this->FBIBindBackBuffer_data.field_0xD != 0) {
        float fVar7 = g_mainRenderTarget->inner->Slot8();
        float fVar8 = g_mainRenderTarget->inner->Slot7();
        float fVar3 = FrameBufferEffects::s_viewportScaleY;
        unsigned int iVar4 = g_mainRenderTarget->Slot2();
        float fVar2 = FrameBufferEffects::s_viewportScaleX;
        unsigned int iVar5 = g_mainRenderTarget->Slot1();
        this->FBIBindBackBuffer_data.field_0x10->Slot1(FrameBufferEffects::s_mainWidth, FrameBufferEffects::s_mainHeight, (unsigned int)((float)iVar5 * fVar2), (unsigned int)((float)iVar4 * fVar3), fVar8, fVar7);
    }
    if (this->FBIBindBackBuffer_data.field_0x10 != 0) {
        Renderer::ViewDevice* p = D3DDriver::D3DGraphicsDriverManager::Get()->Slot7();
        p->Slot68(this->FBIBindBackBuffer_data.field_0x10);
    }
}
