#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

namespace Multithreading {
unsigned int GetCurrentThreadId();
}

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A22AB0
void ::Renderer::ThreadedGraphicsDriver::SetClearStencil(unsigned int stencil)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId) {
        typedef void (__thiscall *WrappedFn)(void*, unsigned int);
        void* d = wrappedDriver;
        WrappedFn f = (WrappedFn)(*(void***)d)[0x38 / 4];
        f(d, stencil);
        return;
    }
    ::Renderer::GraphicsCommandRing* ring = commandRing;
    ring->freeBytes -= 8;
    int left = ring->freeBytes;
    if (!(left > 0)) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = 0x15;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = stencil;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
