// Candidate for 0x00456D20 Renderer::FrameBufferEffects::ClearTargets.

namespace Graphics {
class RenderTarget {
public:
    int pad0[5];
    unsigned flags14;
};

class Driver {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C(void* a);
    virtual void vf30(float r, float g, float b, float a);
    virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44();
    virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54(); virtual void vf58();
    virtual void vf5C(); virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C(); virtual void vf80();
    virtual void vf84(); virtual void vf88(); virtual void vf8C(); virtual void vf90(); virtual void vf94();
    virtual void vf98(); virtual void vf9C(); virtual void vfA0(); virtual void vfA4(); virtual void vfA8();
    virtual void vfAC(); virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC(); virtual void vfD0();
    virtual void vfD4(); virtual void vfD8(); virtual void vfDC(); virtual void vfE0(); virtual void vfE4();
    virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(float* r, float* g, float* b, float* a);
    virtual void vfF4(); virtual void vfF8(); virtual void vfFC(); virtual void vf100(); virtual void vf104();
    virtual void vf108();
    virtual void vf10C(RenderTarget* t, int a, int b, int c);
};

void* __cdecl GetCurrentDriver();
}

template<class T> class FixedArray {
public:
    T* data;
    unsigned int count;
    static T s_default[5];
};

class Core {
public:
    void GetVectorRange(void* outBegin, void* outEnd);
};

extern Core g_autoClearResources;
extern Graphics::RenderTarget* g_mainRenderTarget;

namespace Renderer {

struct ClearColor {
    float r;
    float g;
    float b;
    float a;
};

class FrameBufferResource {
public:
    int pad0[0x54 / 4];
    Graphics::RenderTarget* target54;
    int pad58[(0x70 - 0x58) / 4];
    int unk70;
    ClearColor GetClearColor() const;
};

extern FixedArray<unsigned int> s_boundTargets;

class FrameBufferEffects {
public:
    static void ClearTargets();
};

}

// FUNCTION: 0x00456D20
void Renderer::FrameBufferEffects::ClearTargets()
{
    Renderer::FrameBufferResource** begin;
    Renderer::FrameBufferResource** end;
    g_autoClearResources.GetVectorRange(&begin, &end);
    Graphics::Driver* drv = (Graphics::Driver*)Graphics::GetCurrentDriver();
    Renderer::ClearColor c;
    c.r = 0.0f;
    c.g = 0.0f;
    c.b = 0.0f;
    c.a = 0.0f;
    drv->vfF0(&c.r, &c.g, &c.b, &c.a);
    for (Renderer::FrameBufferResource** it = begin; it < end; ++it) {
        Renderer::FrameBufferResource* res = *it;
        Graphics::RenderTarget* target = res->target54;
        drv->vf10C(target, 0, 1, 1);
        Renderer::ClearColor cc = res->GetClearColor();
        drv->vf30(cc.r, cc.g, cc.b, cc.a);
        drv->vf2C((void*)res->unk70);
        target->flags14 &= ~0x100u;
    }
    drv->vf10C(g_mainRenderTarget, 0, 1, 1);
    Graphics::RenderTarget** slot = FixedArray<Graphics::RenderTarget*>::s_default;
    if (Renderer::s_boundTargets.count > 0) {
        slot = (Graphics::RenderTarget**)Renderer::s_boundTargets.data;
    }
    *slot = g_mainRenderTarget;
    drv->vf30(c.r, c.g, c.b, c.a);
}
