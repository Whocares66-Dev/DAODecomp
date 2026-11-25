#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A23060
void ::Renderer::ThreadedGraphicsDriver::SetRenderState(unsigned int state, unsigned int value)
{
    ::Renderer::GraphicsCommandRing* ring = commandRing;
    ring->freeBytes -= 8;
    if (ring->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = 0xd;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    unsigned int packed = (unsigned int)(unsigned char)state | ((unsigned int)(unsigned char)value << 8);
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = packed;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
