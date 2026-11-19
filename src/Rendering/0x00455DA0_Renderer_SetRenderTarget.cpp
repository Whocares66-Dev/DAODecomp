#include <windows.h>

namespace Multithreading {
class ScopedLock {
public:
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    bool Unlock();
};
}

namespace Graphics {
class RenderTarget {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    int pad[(0x14 - 4) / 4];
    unsigned int flags14;
};

class Driver {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void vfB0(); virtual void vfB4(); virtual void vfB8(); virtual void vfBC();
    virtual void vfC0(); virtual void vfC4(); virtual void vfC8(); virtual void vfCC();
    virtual void vfD0(); virtual void vfD4(); virtual void vfD8(); virtual void vfDC(unsigned int slot);
    virtual void vfE0(); virtual void vfE4(); virtual void vfE8(); virtual void vfEC();
    virtual void vfF0(); virtual void vfF4(); virtual void vfF8(); virtual void vfFC();
    virtual void vf100(); virtual void vf104(); virtual void vf108(); virtual void vf10C(void* view, unsigned int slot, int a, int b);
};

Driver* __cdecl GetCurrentDriver();

template<class T> class FixedArray {
public:
    static T s_default;
};
}

extern int g_renderTargetMutex;
extern unsigned int DAT_00c1e8d4;

class Renderer {
public:
    static Graphics::RenderTarget** s_boundTargets;
    static __forceinline Graphics::RenderTarget** SlotRef(unsigned int slot)
    {
        Graphics::RenderTarget** p = &Graphics::FixedArray<Graphics::RenderTarget*>::s_default;
        if (slot < DAT_00c1e8d4) {
            p = &s_boundTargets[slot];
        }
        return p;
    }
    static void SetRenderTarget(void* view, unsigned int slot);
};

// FUNCTION: 0x00455DA0
void Renderer::SetRenderTarget(void* view, unsigned int slot)
{
    if (slot < 5) {
        Multithreading::ScopedLock lock(&g_renderTargetMutex, false);
        lock.Lock(-1);
        if (*SlotRef(slot) != (Graphics::RenderTarget*)view &&
            (view == 0 || (((Graphics::RenderTarget*)view)->flags14 & 0x100) == 0)) {
            if (*SlotRef(slot) != 0) {
                (*SlotRef(slot))->vf10();
            }
            Graphics::Driver* drv = Graphics::GetCurrentDriver();
            Graphics::RenderTarget** w;
            if (slot >= DAT_00c1e8d4) {
                w = &Graphics::FixedArray<Graphics::RenderTarget*>::s_default;
            } else {
                w = &s_boundTargets[slot];
            }
            *w = (Graphics::RenderTarget*)view;
            lock.Unlock();
            if (view != 0) {
                drv->vf10C(view, slot, 1, 1);
            } else {
                drv->vfDC(slot);
            }
        }
    }
}
