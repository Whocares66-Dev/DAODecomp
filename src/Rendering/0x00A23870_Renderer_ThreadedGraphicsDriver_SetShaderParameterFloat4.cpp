#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A23870
void ::Renderer::ThreadedGraphicsDriver::SetShaderParameterFloat4(void* param, int index, float* data)
{
    ::Renderer::GraphicsCommandRing* ring = commandRing;
    ring->freeBytes += -0x1c;
    if (!(ring->freeBytes > 0)) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes += -0x1c;
    }
    ring = commandRing;
    *(int*)ring->writeCursor = 0x18;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(void**)ring->writeCursor = param;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = index;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = data[0];
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = data[1];
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = data[2];
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(float*)ring->writeCursor = data[3];
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
