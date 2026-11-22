#include <windows.h>
#include "Renderer/GraphicsCommandRing.h"  // verified class header (tools/adopt.py)

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

namespace Renderer {

class ThreadedGraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void SetVertexShader(void* shader);
};

}

// FUNCTION: 0x00A22FF0
void Renderer::ThreadedGraphicsDriver::SetVertexShader(void* shader)
{
    Renderer::GraphicsCommandRing* ring = commandRing;
    ring->freeBytes = ring->freeBytes + -8;
    if (ring->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes + -8;
    }
    ring = commandRing;
    *(int*)ring->writeCursor = 0xb;
    ring->writeCursor = (void**)((int)ring->writeCursor + 4);
    ring = commandRing;
    *(void**)ring->writeCursor = shader;
    ring->writeCursor = (void**)((int)ring->writeCursor + 4);
    InterlockedIncrement((LONG*)&commandRing->pendingCommands);
}
