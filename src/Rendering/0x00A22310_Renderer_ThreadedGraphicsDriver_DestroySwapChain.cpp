#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
namespace Multithreading {
unsigned int GetCurrentThreadId();
}

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A22310
void ::Renderer::ThreadedGraphicsDriver::DestroySwapChain(Graphics::SwapChain* swapChain)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId) {
        typedef void (__thiscall *SlotFn)(void*, void*);
        void* d = wrappedDriver;
        SlotFn f = (SlotFn)(*(void***)d)[5];
        f(d, swapChain);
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
    *(unsigned int*)ring->writeCursor = 0x19;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(void**)ring->writeCursor = swapChain;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
