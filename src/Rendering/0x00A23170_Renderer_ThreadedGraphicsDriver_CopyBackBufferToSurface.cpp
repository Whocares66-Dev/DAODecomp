#include <windows.h>

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

namespace Renderer {

class GraphicsCommandRing {
public:
    int pad0[0x600000 / 4];
    void* writeCursor;
    int pad1[2];
    int freeBytes;
    long pendingCommands;
};

class ThreadedGraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void CopyBackBufferToSurface(void* target, unsigned int backBufferIndex);
};

}

// FUNCTION: 0x00A23170
void Renderer::ThreadedGraphicsDriver::CopyBackBufferToSurface(void* target, unsigned int backBufferIndex)
{
    GraphicsCommandRing* ring = commandRing;
    ring->freeBytes = ring->freeBytes - 12;
    if (ring->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes - 12;
    }
    ring = commandRing;
    *(int*)ring->writeCursor = 0x10;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(void**)ring->writeCursor = target;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(unsigned int*)ring->writeCursor = backBufferIndex;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    InterlockedIncrement(&commandRing->pendingCommands);
}
