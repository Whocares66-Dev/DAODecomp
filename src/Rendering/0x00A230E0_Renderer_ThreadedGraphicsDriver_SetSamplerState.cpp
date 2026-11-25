#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

// FUNCTION: 0x00A230E0
void ::Renderer::ThreadedGraphicsDriver::SetSamplerState(int sampler, int state, int value)
{
    GraphicsCommandRing* r = commandRing;
    r->freeBytes = r->freeBytes - 12;
    if (r->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 12;
    }
    r = commandRing;
    *(int*)r->writeCursor = 14;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(unsigned int*)r->writeCursor = (unsigned char)sampler | ((unsigned int)(unsigned char)state << 8);
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(unsigned int*)r->writeCursor = value;
    r->writeCursor = (char*)r->writeCursor + 4;
    InterlockedIncrement(reinterpret_cast<volatile LONG*>(&commandRing->pendingCommands));
}
