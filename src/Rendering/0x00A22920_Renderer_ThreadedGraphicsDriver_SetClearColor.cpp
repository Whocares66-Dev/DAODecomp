#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
namespace Multithreading {
unsigned int GetCurrentThreadId();
}

extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A22920
void ::Renderer::ThreadedGraphicsDriver::SetClearColor(float r, float g, float b, float a)
{
    typedef void (__thiscall *SlotFn)(void*, float, float, float, float);
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId) {
        void* d = wrappedDriver;
        SlotFn f = (SlotFn)(*(void***)d)[12];
        f(d, r, g, b, a);
        return;
    }
    ::Renderer::GraphicsCommandRing* ring = commandRing;
    ring->freeBytes += -0x14;
    if (!(ring->freeBytes > 0)) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes += -0x14;
    }
    ring = commandRing;
    *(int*)ring->writeCursor = 0x13;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = r;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = g;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = b;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = a;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
