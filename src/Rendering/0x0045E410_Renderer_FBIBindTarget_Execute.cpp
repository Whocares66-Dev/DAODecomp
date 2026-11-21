#include <windows.h>
#include "Renderer/FrameBufferInstruction.h"

class Graphics {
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
    virtual Graphics* Slot7();
    static D3DGraphicsDriverManager* Get();
};
}

class RenderObj {
public:
    virtual void s0();
    virtual void Run(unsigned a, unsigned b, unsigned c, unsigned d, float e, float f);
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual float Slot7();
    virtual float Slot8();
};

class RenderView {
public:
    virtual void s0();
    virtual unsigned Slot1();
    virtual unsigned Slot2();
    int pad4[3];
    RenderObj* field10;
};

class RenderTarget {
public:
    int pad0[0x15];
    RenderView* view54;
};

namespace Renderer {
void SetRenderTarget(void* view, unsigned int slot);

class FrameBufferEffects { public:
static float s_viewportScaleX;
static float s_viewportScaleY;
static unsigned s_mainWidth;
static unsigned s_mainHeight;
};

class FBIBindTarget : public FrameBufferInstruction {
public:

    unsigned slotC;
    RenderTarget* target10;
    unsigned char flag14;
    RenderObj* field18;
    virtual ~FBIBindTarget();
    virtual void Execute();
    virtual void Refresh();
};
}

extern RenderView* g_mainRenderTarget;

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



