namespace Multithreading {
class Mutex {
public:
    char pad0[0x20];
    bool Lock(int timeout);
    bool Unlock();
};
}

namespace Graphics {
class RenderTarget {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
};
}

template<class T> class FixedArray;
template<> class FixedArray<Graphics::RenderTarget*> {
public:
    static Graphics::RenderTarget* s_default;
};

extern Multithreading::Mutex g_renderTargetMutex;
extern int DAT_00c1e8d4;

class Renderer {
public:
    static Graphics::RenderTarget** s_boundTargets;
    static void ReleaseRenderTargets(unsigned char release);
};

__forceinline Graphics::RenderTarget** BoundSlot(unsigned i)
{
    if (!(i < (unsigned)DAT_00c1e8d4)) {
        return &FixedArray<Graphics::RenderTarget*>::s_default;
    }
    return &Renderer::s_boundTargets[i];
}

// FUNCTION: 0x00455EC0
void __cdecl Renderer::ReleaseRenderTargets(unsigned char release)
{
    g_renderTargetMutex.Lock(-1);
    unsigned i = 0;
    do {
        if (*BoundSlot(i) != 0 && release != 0) {
            (*BoundSlot(i))->slot4();
        }
        Graphics::RenderTarget** p = BoundSlot(i);
        i = i + 1;
        *p = 0;
    } while (i < 5);
    g_renderTargetMutex.Unlock();
}
