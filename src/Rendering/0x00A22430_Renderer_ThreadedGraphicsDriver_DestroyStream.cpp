#include "Renderer/ThreadedGraphicsDriver.h"
#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

namespace Multithreading {
unsigned int GetCurrentThreadId();
}

#include "Eclipse/IGraphicsInternal.h"
extern Eclipse::IGraphicsInternal* g_graphics;

namespace Renderer {

// FUNCTION: 0x00A22430
void ::Renderer::ThreadedGraphicsDriver::DestroyStream(Graphics::RenderStream* stream)
{
    if (Multithreading::GetCurrentThreadId() == g_renderThreadId) {
        wrappedDriver->DestroyStream(stream);
        return;
    }
    GraphicsCommandRing* r = commandRing;
    r->freeBytes = r->freeBytes - 8;
    if (r->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        r->freeBytes = r->freeBytes - 8;
    }
    r = commandRing;
    *(int*)r->writeCursor = 0x1b;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(void**)r->writeCursor = stream;
    r->writeCursor = (char*)r->writeCursor + 4;
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}

}
