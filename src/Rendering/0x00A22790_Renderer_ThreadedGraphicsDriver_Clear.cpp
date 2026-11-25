#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A22790
void ::Renderer::ThreadedGraphicsDriver::Clear(unsigned int flags)
{
    GraphicsCommandRing* r = commandRing;
    r->freeBytes = r->freeBytes - 8;
    if (r->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 8;
    }
    r = commandRing;
    *(int*)r->writeCursor = 3;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(unsigned int*)r->writeCursor = flags;
    r->writeCursor = (char*)r->writeCursor + 4;
    InterlockedIncrement((volatile LONG*)&commandRing->pendingCommands);
}
