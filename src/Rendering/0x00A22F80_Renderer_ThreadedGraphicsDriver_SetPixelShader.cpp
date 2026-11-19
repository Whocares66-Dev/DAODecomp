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
    unsigned int* writeCursor;   // 0x600000
    int unk04;
    int unk08;
    int freeBytes;               // 0x60000c
    volatile LONG pendingCommands; // 0x600010
};

class ThreadedGraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void SetPixelShader(void* shader);
};

}

// FUNCTION: 0x00A22F80
void Renderer::ThreadedGraphicsDriver::SetPixelShader(void* shader)
{
    GraphicsCommandRing* ring = commandRing;
    ring->freeBytes = ring->freeBytes - 8;
    if (ring->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes = ring->freeBytes - 8;
    }
    ring = commandRing;
    *ring->writeCursor = 0xc;
    ring->writeCursor++;
    ring = commandRing;
    *ring->writeCursor = (unsigned int)shader;
    ring->writeCursor++;
    InterlockedIncrement(&commandRing->pendingCommands);
}
