#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A23170
void ::Renderer::ThreadedGraphicsDriver::CopyBackBufferToSurface(void* target, int backBufferIndex)
{
    GraphicsCommandRing* ring = commandRing;
    ring->freeBytes = ring->freeBytes - 12;
    if (ring->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes - 12;
    }
    ring = commandRing;
    *(int*)ring->writeCursor = 0x10;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(void**)ring->writeCursor = target;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = backBufferIndex;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((volatile LONG*)&commandRing->pendingCommands);
}
