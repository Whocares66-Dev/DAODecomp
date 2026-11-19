// Candidate for 0x00A235C0 Renderer::ThreadedGraphicsDriver::vfunction68.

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

#include <windows.h>

namespace Renderer {

class GraphicsCommandRing {
public:
    int pad0[0x180000];
    void* writeCursor;
    int unk600004[2];
    int freeBytes;
    int pendingCommands;
};

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void vfunction68(void* object);
};

}

// FUNCTION: 0x00A235C0
void Renderer::ThreadedGraphicsDriver::vfunction68(void* object)
{
    GraphicsCommandRing* r = commandRing;
    r->freeBytes += -8;
    if (r->freeBytes <= 0) {
        g_graphics->WaitForRenderThread();
        r->freeBytes += -8;
    }
    r = commandRing;
    *(int*)r->writeCursor = 10;
    r->writeCursor = (char*)r->writeCursor + 4;
    r = commandRing;
    *(void**)r->writeCursor = object;
    r->writeCursor = (char*)r->writeCursor + 4;
    InterlockedIncrement((long*)&commandRing->pendingCommands);
}
