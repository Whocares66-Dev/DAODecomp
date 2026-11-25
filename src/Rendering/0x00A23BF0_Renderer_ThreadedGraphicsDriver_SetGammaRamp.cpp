#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include <string.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A23BF0
void ::Renderer::ThreadedGraphicsDriver::SetGammaRamp(const int* red, const int* green, const int* blue)
{
    ::Renderer::GraphicsCommandRing* ring = commandRing;
    ring->freeBytes -= 8;
    if (!(ring->freeBytes > 0)) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = 0x24;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    char* buf = (char*)::operator new(0x600);
    memcpy(buf, red, 512);
    memcpy(buf + 0x200, red, 512);
    memcpy(buf + 0x400, red, 512);
    ring = commandRing;
    *(char**)ring->writeCursor = buf;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
