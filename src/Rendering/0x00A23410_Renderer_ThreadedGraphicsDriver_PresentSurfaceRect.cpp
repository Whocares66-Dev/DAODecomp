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
    char pad0[0x600000];
    void* writeCursor;
    int pad1[2];
    int freeBytes;
    int pendingCommands;
};

class ThreadedGraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void PresentSurfaceRect(void* surface, int a, int b, int c, int d, int e);
};

}

// FUNCTION: 0x00A23410
void Renderer::ThreadedGraphicsDriver::PresentSurfaceRect(void* surface, int a, int b, int c, int d, int e)
{
    GraphicsCommandRing* ring = commandRing;
    ring->freeBytes = ring->freeBytes - 0x1c;
    if (ring->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes - 0x1c;
    }
    ring = commandRing;
    *(int*)ring->writeCursor = 8;
    ring->writeCursor = (char*)ring->writeCursor + 4;

    ring = commandRing;
    *(void**)ring->writeCursor = surface;
    ring->writeCursor = (char*)ring->writeCursor + 4;

    ring = commandRing;
    *(int*)ring->writeCursor = a;
    ring->writeCursor = (char*)ring->writeCursor + 4;

    ring = commandRing;
    *(int*)ring->writeCursor = b;
    ring->writeCursor = (char*)ring->writeCursor + 4;

    ring = commandRing;
    *(int*)ring->writeCursor = c;
    ring->writeCursor = (char*)ring->writeCursor + 4;

    ring = commandRing;
    *(int*)ring->writeCursor = d;
    ring->writeCursor = (char*)ring->writeCursor + 4;

    ring = commandRing;
    *(int*)ring->writeCursor = e;
    ring->writeCursor = (char*)ring->writeCursor + 4;

    InterlockedIncrement((long*)&commandRing->pendingCommands);
}
