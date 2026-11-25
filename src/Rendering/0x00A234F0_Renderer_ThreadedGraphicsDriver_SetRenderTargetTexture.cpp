#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A234F0
void ::Renderer::ThreadedGraphicsDriver::SetRenderTargetTexture(Graphics::RenderTarget* texture, int index, bool a, bool b)
{
    GraphicsCommandRing* ring = commandRing;
    ring->freeBytes -= 20;
    if (!(ring->freeBytes > 0)) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 20;
    }
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = 9;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(void**)ring->writeCursor = texture;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = index;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = a ? 1 : 0;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = b ? 1 : 0;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
    *((unsigned int*)texture + 5) |= 0x100;
}
