// Candidate for 0x00A23200 Renderer::ThreadedGraphicsDriver::UnbindRenderTarget.

#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)
namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

#include <windows.h>

namespace Renderer {

class ThreadedGraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void UnbindRenderTarget(int index);
};

}

// FUNCTION: 0x00A23200
void Renderer::ThreadedGraphicsDriver::UnbindRenderTarget(int index)
{
    GraphicsCommandRing* r = commandRing;
    r->freeBytes += -8;
    if (r->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        r->freeBytes += -8;
    }
    r = commandRing;
    *(int*)r->writeCursor = 5;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(int*)r->writeCursor = index;
    r->writeCursor = (char*)r->writeCursor + 4;
    InterlockedIncrement(reinterpret_cast<volatile LONG*>(&commandRing->pendingCommands));
}
