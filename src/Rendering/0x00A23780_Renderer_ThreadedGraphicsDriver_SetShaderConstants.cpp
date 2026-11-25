#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A23780
void ::Renderer::ThreadedGraphicsDriver::SetShaderConstants(int startRegister, const void* data, int count, bool vertex, bool isFloat)
{
    ::Renderer::GraphicsCommandRing* ring = commandRing;
    ring->freeBytes -= 0x18;
    int left = ring->freeBytes;
    if (left > 0) goto skip;
    g_graphics->WaitForRenderThread();
    ring->freeBytes -= 0x18;
skip:;
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = 0x17;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = startRegister;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(const void**)ring->writeCursor = data;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = count;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = (unsigned int)(vertex != false);
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = (unsigned int)(isFloat != false);
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
