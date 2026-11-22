#include "../../include/Renderer/FBIBindTarget.h"

struct SubmitDriver {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void Release(void* handle);
};

SubmitDriver* GetSubmitDriver();

namespace Graphics {
void* __cdecl GetCurrentDriver();
}

namespace Graphics {
struct GraphicsDriver {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual ::RenderObj* CreateViewport();  // slot 15 (+0x3c)
};
}

extern RenderView* g_mainRenderTarget;

class GraphicsDevice {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53(); virtual void s54(); virtual void s55();
    virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59();
    virtual void s60(); virtual void s61(); virtual void s62(); virtual void s63();
    virtual void s64(); virtual void s65(); virtual void s66(); virtual void s67();
    virtual void Slot68(void* p);
};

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
    virtual GraphicsDevice* Slot7();
    static D3DGraphicsDriverManager* Get();
};
}

namespace Renderer {
void SetRenderTarget(void* view, unsigned int slot);
}

namespace Renderer {
class FrameBufferEffects { public:
static float s_viewportScaleX;
static float s_viewportScaleY;
static unsigned s_mainWidth;
static unsigned s_mainHeight;
};
}

// From src/Rendering/0x0045D7E0_Renderer_FBIBindTarget_FBIBindTarget.cpp
// FUNCTION: 0x0045D7E0
Renderer::FBIBindTarget::~FBIBindTarget()
{
    if (field18 != 0) {
        GetSubmitDriver()->Release(field18);
        field18 = 0;
    }
}

// From src/Rendering/0x0045E190_Renderer_FBIBindTarget_FBIBindTarget.cpp
// FUNCTION: 0x0045E190
Renderer::FBIBindTarget::FBIBindTarget(RenderTarget* target, int slot, int viewportMode)
{
    if (target == 0 || target->unk28 != 0) {
        field0C = slot;
        target10 = target;
        field14 = viewportMode == 1;
        if (viewportMode == 1 || viewportMode == 2) {
            field18 = ((Graphics::GraphicsDriver*)Graphics::GetCurrentDriver())->CreateViewport();
            RenderView* s = target->view54;
            RenderObj* in = s->field10;
            unsigned w = s->GetW();
            unsigned h = s->GetH();
            float sy = Renderer::FrameBufferEffects::s_viewportScaleY;
            unsigned mh = Renderer::FrameBufferEffects::s_mainHeight;
            float sx = Renderer::FrameBufferEffects::s_viewportScaleX;
            unsigned mrh = g_mainRenderTarget->GetH();
            unsigned mw = Renderer::FrameBufferEffects::s_mainWidth;
            unsigned mrw = g_mainRenderTarget->GetW();
            field18->Run((unsigned)(((float)mw / (float)mrw) * (float)w),
                (unsigned)(((float)mh / (float)mrh) * (float)h),
                (unsigned)((float)w * sx), (unsigned)((float)h * sy), in->Slot7(), in->Slot8());
        } else {
            field18 = 0;
        }
        enabled = true;
    }
}

// From src/Rendering/0x0045E410_Renderer_FBIBindTarget_Execute.cpp
#define Graphics GraphicsDevice
#define Slot1 GetW
#define Slot2 GetH
// FUNCTION: 0x0045E410
void Renderer::FBIBindTarget::Execute()
{
    if (enabled == 0) {
        return;
    }
    if (target10 != 0) {
        RenderView* first = target10->view54;
        SetRenderTarget(first, slotC);
        RenderView* view = target10->view54;
        Graphics* g = D3DDriver::D3DGraphicsDriverManager::Get()->Slot7();
        RenderObj* o = view->field10;
        if (flag14 != 0) {
            unsigned b = view->Slot1();
            unsigned c = view->Slot2();
            float sy = FrameBufferEffects::s_viewportScaleY;
            unsigned mh = FrameBufferEffects::s_mainHeight;
            float sx = FrameBufferEffects::s_viewportScaleX;
            unsigned d = g_mainRenderTarget->Slot2();
            unsigned mw = FrameBufferEffects::s_mainWidth;
            unsigned e = g_mainRenderTarget->Slot1();
            
            
            
            field18->Run((unsigned)(((float)mw / (float)e) * (float)b),
                    (unsigned)(((float)mh / (float)d) * (float)c),
                    (unsigned)((float)b * sx),
                    (unsigned)((float)c * sy),
                    o->Slot7(), o->Slot8());
        }
        if (field18 != 0) {
            g->Slot68(field18);
        } else {
            g->Slot68(o);
        }
        return;
    }
    SetRenderTarget(0, slotC);
}

#undef Graphics
#undef Slot1
#undef Slot2
#define field18 refreshField18
// From src/Rendering/0x0045E650_Renderer_FBIBindTarget_Refresh.cpp
// FUNCTION: 0x0045E650
void Renderer::FBIBindTarget::Refresh() {
 RenderOwner* owner = field10;
 if (owner) {
  ViewScaler* s = owner->scaler;
  if (field18) {
   float sy = FrameBufferEffects::s_viewportScaleY;
   float sx = FrameBufferEffects::s_viewportScaleX;
   unsigned h = FrameBufferEffects::s_mainHeight;
   unsigned a = g_mainRenderTarget->v8();
   unsigned w = FrameBufferEffects::s_mainWidth;
   unsigned b = g_mainRenderTarget->v4();
   field18->v4((unsigned)((float)s->v4() * ((float)w / (float)b)),
               (unsigned)((float)s->v8() * ((float)h / (float)a)),
               (unsigned)((float)s->v4() * sx),
               (unsigned)((float)s->v8() * sy),
               field18->v1C(), field18->v20());
  }
 }
}
