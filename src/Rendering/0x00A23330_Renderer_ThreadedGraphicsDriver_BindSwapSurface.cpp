// Candidate for 0x00A23330 Renderer::ThreadedGraphicsDriver::BindSwapSurface.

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
class GraphicsCommandRing;

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void BindSwapSurface(void* surface);
};

}

// FUNCTION: 0x00A23330
void Renderer::ThreadedGraphicsDriver::BindSwapSurface(void* surface)
{
    char* ring = (char*)commandRing;
    *(int*)(ring + 0x60000c) -= 8;
    if (*(int*)(ring + 0x60000c) <= 0) {
        g_graphics->WaitForRenderThread();
        *(int*)(ring + 0x60000c) -= 8;
    }
    ring = (char*)commandRing;
    **(int**)(ring + 0x600000) = 6;
    *(char**)(ring + 0x600000) += 4;
    ring = (char*)commandRing;
    *(void**)*(char**)(ring + 0x600000) = surface;
    *(char**)(ring + 0x600000) += 4;
    ring = (char*)commandRing;
    InterlockedIncrement((long*)(ring + 0x600010));
}
