// Candidate for 0x0045E820 Renderer::FBIBindBackBuffer::FBIBindBackBuffer.

// The verified header labels the Execute slot _purecall; restore its actual name.
#define _purecall Execute
#include "Renderer/FrameBufferInstruction.h"
#undef _purecall

namespace Graphics {
void* __cdecl GetCurrentDriver();
}

namespace Renderer {

class ViewDevice {
public:
    virtual void Slot0();
    virtual void Slot1(int a, int b, int c, int d, float e, float f);
};

}
namespace Graphics {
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
    virtual Renderer::ViewDevice* Slot15();
};
}
namespace Renderer {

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

namespace FrameBufferEffects {
extern float s_viewportScaleX;
extern float s_viewportScaleY;
extern int s_mainWidth;
extern int s_mainHeight;
}

// Initialize the base fields before the derived vftable is installed. The shared
// header has no initializing constructor; self-copy initialization preserves the
// base-construction ordering without a replacement class declaration.
__forceinline FrameBufferInstruction& InitInstruction(FrameBufferInstruction* p) {
    p->enabled = 0;
    p->unk8 = 9;
    return *p;
}

class FBIBindBackBuffer : public FrameBufferInstruction {
public:
    char pad_c;
    unsigned char field_0xD;
    char pad_e[2];
    ViewDevice* field_0x10;
    FBIBindBackBuffer(int viewportMode);
    virtual void Execute();
    virtual void Refresh();
};

}

extern Renderer::RenderTargetOuter* g_mainRenderTarget;

// FUNCTION: 0x0045E820
Renderer::FBIBindBackBuffer::FBIBindBackBuffer(int viewportMode)
    : FrameBufferInstruction(InitInstruction(this))
{
    this->field_0xD = viewportMode == 1;
    this->field_0x10 = 0;
    if (viewportMode == 1 || viewportMode == 2) {
        Graphics::GraphicsDriver* drv = (Graphics::GraphicsDriver*)Graphics::GetCurrentDriver();
        this->field_0x10 = drv->Slot15();
        float fVar8 = g_mainRenderTarget->inner->Slot8();
        float fVar9 = g_mainRenderTarget->inner->Slot7();
        float fVar3 = Renderer::FrameBufferEffects::s_viewportScaleY;
        unsigned int iVar6 = g_mainRenderTarget->Slot2();
        float fVar2 = Renderer::FrameBufferEffects::s_viewportScaleX;
        unsigned int iVar7 = g_mainRenderTarget->Slot1();
        this->field_0x10->Slot1(Renderer::FrameBufferEffects::s_mainWidth, Renderer::FrameBufferEffects::s_mainHeight, (unsigned int)((float)iVar7 * fVar2), (unsigned int)((float)iVar6 * fVar3), fVar9, fVar8);
    }
    this->enabled = 1;
}
