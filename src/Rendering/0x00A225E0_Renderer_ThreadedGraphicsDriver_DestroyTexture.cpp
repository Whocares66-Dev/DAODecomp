#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

namespace Multithreading {
unsigned int GetCurrentThreadId();
}

extern unsigned int g_renderThreadId;

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}
extern Eclipse::IGraphicsInternal* g_graphics;

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};
}

namespace Renderer {

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void DestroyTexture(int handle);
};

}

// FUNCTION: 0x00A225E0
void Renderer::ThreadedGraphicsDriver::DestroyTexture(int handle)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId) {
        typedef void (__thiscall *SlotFn)(void*, int);
        SlotFn f = (SlotFn)(*(void***)wrappedDriver)[0x31];
        f(wrappedDriver, handle);
        return;
    }
    GraphicsCommandRing* ring = commandRing;
    ring->freeBytes = ring->freeBytes + -8;
    if (!(ring->freeBytes > 0)) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes + -8;
    }
    ring = commandRing;
    *(int*)ring->writeCursor = 0x1e;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = handle;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
