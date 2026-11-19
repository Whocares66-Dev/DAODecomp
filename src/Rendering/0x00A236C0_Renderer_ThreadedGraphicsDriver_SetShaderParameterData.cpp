// Candidate for 0x00A236C0 Renderer::ThreadedGraphicsDriver::SetShaderParameterData.

#include <windows.h>
#include <string.h>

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
    int unk600004;
    int unk600008;
    int freeBytes;
    long pendingCommands;
};

class ThreadedGraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void SetShaderParameterData(void* param, int index, void* data, int size);
};

}

// FUNCTION: 0x00A236C0
void Renderer::ThreadedGraphicsDriver::SetShaderParameterData(void* param, int index, void* data, int size)
{
    GraphicsCommandRing* ring = commandRing;
    int total = size + 0x10;
    ring->freeBytes -= total;
    if (ring->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= total;
    }
    ring = commandRing;
    *(int*)ring->writeCursor = 0x16;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(void**)ring->writeCursor = param;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = index;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    *(int*)ring->writeCursor = size;
    ring->writeCursor = (char*)ring->writeCursor + 4;
    ring = commandRing;
    memcpy(ring->writeCursor, data, size);
    ring->writeCursor = (char*)ring->writeCursor + size;
    InterlockedIncrement(&commandRing->pendingCommands);
}
