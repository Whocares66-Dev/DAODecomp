#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

namespace Multithreading {
unsigned int GetCurrentThreadId();
}

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A22700
void ::Renderer::ThreadedGraphicsDriver::DestroyFontGlyphBatch(void* batch)
{
    if (Multithreading::GetCurrentThreadId() == (unsigned int)g_renderThreadId) {
        typedef void (__thiscall *SlotFn)(void*, void*);
        void* d = wrappedDriver;
        SlotFn f = (SlotFn)(*(void***)d)[58];
        f(d, batch);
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
    *(unsigned int*)ring->writeCursor = 0x20;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(void**)ring->writeCursor = batch;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
