// Candidate for 0x00A233A0 Renderer::ThreadedGraphicsDriver::PresentSurface.

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void WaitForRenderThread();
};
}

extern Eclipse::IGraphicsInternal* g_graphics;

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile* addend);

namespace Renderer {

class GraphicsCommandRing {
public:
    char pad0[0x600000];
    void** writeCursor;
    int pad1[2];
    int freeBytes;
    long pendingCommands;
};

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void PresentSurface(void* surface);
};

}

// FUNCTION: 0x00A233A0
void Renderer::ThreadedGraphicsDriver::PresentSurface(void* surface)
{
    GraphicsCommandRing* ring = commandRing;
    ring->freeBytes -= 8;
    if (ring->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        ring->freeBytes -= 8;
    }
    ring = commandRing;
    *(int*)ring->writeCursor = 7;
    ring->writeCursor++;
    ring = commandRing;
    *ring->writeCursor = surface;
    ring->writeCursor++;
    InterlockedIncrement(&commandRing->pendingCommands);
}
