#include <windows.h>
namespace Renderer {
class FrameBufferInstruction {
public:
    FrameBufferInstruction() : enabled(0), unk8(10) {}
    virtual ~FrameBufferInstruction();
    virtual void Execute() = 0;
    virtual void Refresh();
    unsigned char enabled;
    char pad_0005[3];
    int unk8;
};
}

namespace Graphics {
void* __cdecl GetCurrentDriver();
}

struct RenderObj;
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

struct RenderObj {  // viewport and render object interface
    virtual void v0();
    virtual void Run(unsigned a, unsigned b, unsigned c, unsigned d, float e, float f);
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual float Slot7();  // slot 7 (+0x1c)
    virtual float Slot8();          // slot 8 (+0x20)
};

struct RenderView {  // object at target+0x54 and g_mainRenderTarget
    virtual void v0();
    virtual int GetW();    // slot 1 (+4)
    virtual int GetH();    // slot 2 (+8)
    char pad4[0xc];
    RenderObj* field10;          // +0x10
};

struct RenderTarget {
    char pad0[0x28];
    char unk28;
    char pad1[0x54 - 0x29];
    RenderView* view54;
};

namespace Renderer {
namespace FrameBufferEffects {
extern float s_viewportScaleX;
extern float s_viewportScaleY;
extern unsigned s_mainWidth;
extern unsigned s_mainHeight;
}
}

extern RenderView* g_mainRenderTarget;

namespace Renderer {
class FBIBindTarget : public FrameBufferInstruction {
public:
    int field0C;
    RenderTarget* target10;
    bool field14;
    RenderObj* field18;
    FBIBindTarget(RenderTarget* target, int slot, int viewportMode);
    virtual ~FBIBindTarget();
    virtual void Execute();
    virtual void Refresh();
};
}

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
