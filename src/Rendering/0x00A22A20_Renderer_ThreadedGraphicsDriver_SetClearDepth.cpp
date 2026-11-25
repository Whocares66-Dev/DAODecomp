#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

namespace Multithreading {
unsigned int GetCurrentThreadId();
}

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A22A20
void ::Renderer::ThreadedGraphicsDriver::SetClearDepth(float z)
{
    if (Multithreading::GetCurrentThreadId() == (unsigned int)g_renderThreadId) {
        typedef void (__thiscall *SlotFn)(void*, float);
        void* d = wrappedDriver;
        SlotFn f = (SlotFn)(*(void***)d)[13];
        f(d, z);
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
    *(unsigned int*)ring->writeCursor = 0x14;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = z;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
