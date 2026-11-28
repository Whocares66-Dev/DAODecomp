#include "Renderer/FBIBindBackBuffer.h"

namespace Graphics
{
void *__cdecl GetCurrentDriver();
}

namespace Graphics
{
class GraphicsDriver
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual float Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual Renderer::ViewDevice *Slot15();
};
} // namespace Graphics

namespace Renderer
{
class RenderTargetInner
{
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
} // namespace Renderer

namespace Renderer
{
class RenderTargetOuter
{
  public:
    virtual void Slot0();
    virtual unsigned int Slot1();
    virtual unsigned int Slot2();
    char pad[0x0c];
    RenderTargetInner *inner;
};
} // namespace Renderer

namespace Renderer
{
namespace FrameBufferEffects
{
extern float s_viewportScaleX;
}
} // namespace Renderer

namespace Renderer
{
namespace FrameBufferEffects
{
extern float s_viewportScaleY;
}
} // namespace Renderer

namespace Renderer
{
namespace FrameBufferEffects
{
extern int s_mainWidth;
}
} // namespace Renderer

namespace Renderer
{
namespace FrameBufferEffects
{
extern int s_mainHeight;
}
} // namespace Renderer

extern Renderer::RenderTargetOuter *g_mainRenderTarget;

namespace Renderer
{
void __cdecl BindMainRenderTarget(unsigned char flag);
}

namespace Renderer
{
class ViewDevice
{
  public:
    virtual void Slot0();
    virtual void Slot1(int a, int b, int c, int d, float e, float f);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual float Slot7();
    virtual float Slot8();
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
    virtual void Slot68(void *p);
};
} // namespace Renderer

namespace D3DDriver
{
class D3DGraphicsDriverManager
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual Renderer::ViewDevice *Slot7();
    static D3DGraphicsDriverManager *Get();
};
} // namespace D3DDriver

// From
// src/Rendering/0x0045E820_Renderer_FBIBindBackBuffer_FBIBindBackBuffer.cpp
// FUNCTION: 0x0045E820
Renderer::FBIBindBackBuffer::FBIBindBackBuffer(int viewportMode) : FrameBufferInstruction(9)
{
    this->field_0xD = viewportMode == 1;
    this->field_0x10 = 0;
    if (viewportMode == 1 || viewportMode == 2)
    {
        Graphics::GraphicsDriver *drv = (Graphics::GraphicsDriver *)Graphics::GetCurrentDriver();
        this->field_0x10 = drv->Slot15();
        float fVar8 = g_mainRenderTarget->inner->Slot8();
        float fVar9 = g_mainRenderTarget->inner->Slot7();
        float fVar3 = Renderer::FrameBufferEffects::s_viewportScaleY;
        unsigned int iVar6 = g_mainRenderTarget->Slot2();
        float fVar2 = Renderer::FrameBufferEffects::s_viewportScaleX;
        unsigned int iVar7 = g_mainRenderTarget->Slot1();
        this->field_0x10->Slot1(Renderer::FrameBufferEffects::s_mainWidth, Renderer::FrameBufferEffects::s_mainHeight,
                                (unsigned int)((float)iVar7 * fVar2), (unsigned int)((float)iVar6 * fVar3), fVar9,
                                fVar8);
    }
    this->enabled = 1;
}

// From src/Rendering/0x0045E9D0_Renderer_FBIBindBackBuffer_Execute.cpp
// FUNCTION: 0x0045E9D0
void Renderer::FBIBindBackBuffer::Execute()
{
    if (this->enabled == 0)
    {
        return;
    }
    Renderer::BindMainRenderTarget(this->field_0x10 == 0);
    if (this->field_0xD != 0)
    {
        float fVar7 = g_mainRenderTarget->inner->Slot8();
        float fVar8 = g_mainRenderTarget->inner->Slot7();
        float fVar3 = FrameBufferEffects::s_viewportScaleY;
        unsigned int iVar4 = g_mainRenderTarget->Slot2();
        float fVar2 = FrameBufferEffects::s_viewportScaleX;
        unsigned int iVar5 = g_mainRenderTarget->Slot1();
        this->field_0x10->Slot1(FrameBufferEffects::s_mainWidth, FrameBufferEffects::s_mainHeight,
                                (unsigned int)((float)iVar5 * fVar2), (unsigned int)((float)iVar4 * fVar3), fVar8,
                                fVar7);
    }
    if (this->field_0x10 != 0)
    {
        Renderer::ViewDevice *p = D3DDriver::D3DGraphicsDriverManager::Get()->Slot7();
        p->Slot68(this->field_0x10);
    }
}

// From src/Rendering/0x0045EB20_Renderer_FBIBindBackBuffer_Refresh.cpp
// FUNCTION: 0x0045EB20
void Renderer::FBIBindBackBuffer::Refresh()
{
    if (field_0x10 != 0)
    {
        float sy = FrameBufferEffects::s_viewportScaleY;
        unsigned int h = g_mainRenderTarget->Slot2();
        float sx = FrameBufferEffects::s_viewportScaleX;
        unsigned int w = g_mainRenderTarget->Slot1();
        int mh = FrameBufferEffects::s_mainHeight;
        int mw = FrameBufferEffects::s_mainWidth;
        field_0x10->Slot1(mw, mh, (unsigned int)((float)w * sx), (unsigned int)((float)h * sy), field_0x10->Slot7(),
                          field_0x10->Slot8());
    }
}
