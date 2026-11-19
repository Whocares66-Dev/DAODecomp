// Candidate for 0x00A223A0 Renderer::ThreadedGraphicsDriver::DestroyViewport.

namespace Multithreading {
unsigned int GetCurrentThreadId();
}

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile* addend);

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

extern unsigned int g_renderThreadId;
extern Eclipse::IGraphicsInternal* g_graphics;

namespace Renderer {

struct GraphicsCommandRing {
    char pad0[0x600000];
    void* writeCursor;      // +0x600000
    int unk600004;
    int unk600008;
    int freeBytes;          // +0x60000c
    int pendingCommands;    // +0x600010
};

class ThreadedGraphicsDriver {
public:
    virtual void slot0();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void DestroyViewport(void* viewport);
};

}

// FUNCTION: 0x00A223A0
void Renderer::ThreadedGraphicsDriver::DestroyViewport(void* viewport)
{
    typedef void (__thiscall *SlotFn)(void*, void*);
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId) {
        void* d = wrappedDriver;
        SlotFn f = (SlotFn)(*(void***)d)[16];
        f(d, viewport);
        return;
    }
    GraphicsCommandRing* r = commandRing;
    r->freeBytes = r->freeBytes - 8;
    if (r->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 8;
    }
    r = commandRing;
    *(int*)r->writeCursor = 0x1a;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(void**)r->writeCursor = viewport;
    r->writeCursor = (char*)r->writeCursor + 4;
    InterlockedIncrement((long volatile*)&commandRing->pendingCommands);
}
