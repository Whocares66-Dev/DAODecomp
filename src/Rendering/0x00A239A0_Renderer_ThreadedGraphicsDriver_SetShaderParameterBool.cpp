#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A239A0
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterBool(void* param, int index, bool value)
{
    ::Renderer::GraphicsCommandRing* ring = commandRing;
    ring->freeBytes -= 16;
    int left = ring->freeBytes;
    if (!(left > 0)) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 16;
    }
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = 0x22;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(void**)ring->writeCursor = param;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = index;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = (unsigned int)(value != false);
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
