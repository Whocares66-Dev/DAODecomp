#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A23270
void ::Renderer::ThreadedGraphicsDriver::StretchRect(void* src, void* dst, const tagRECT* srcRect, const tagRECT* dstRect, int filter)
{
    ::Renderer::GraphicsCommandRing* ring = commandRing;
    ring->freeBytes -= 0x18;
    if (!(ring->freeBytes > 0)) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 0x18;
    }
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = 0x21;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(void**)ring->writeCursor = src;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(void**)ring->writeCursor = dst;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(void**)ring->writeCursor = (void*)srcRect;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(void**)ring->writeCursor = (void*)dstRect;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = filter;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
