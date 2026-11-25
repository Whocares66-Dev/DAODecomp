#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A22F80
void ::Renderer::ThreadedGraphicsDriver::SetPixelShader(void* shader)
{
    GraphicsCommandRing* ring = commandRing;
    ring->freeBytes = ring->freeBytes - 8;
    if (ring->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes - 8;
    }
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = 0xc;
    ring->writeCursor = (unsigned int*)ring->writeCursor + 1;
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = (unsigned int)shader;
    ring->writeCursor = (unsigned int*)ring->writeCursor + 1;
    InterlockedIncrement((volatile LONG*)&commandRing->pendingCommands);
}
