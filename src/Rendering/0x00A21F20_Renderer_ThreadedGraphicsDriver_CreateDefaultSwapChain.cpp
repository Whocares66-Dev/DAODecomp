// Candidate for 0x00A21F20 ::Renderer::ThreadedGraphicsDriver::CreateDefaultSwapChain.

namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};
}

namespace Renderer {
class GraphicsCommandRing;

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void* CreateDefaultSwapChain();
};
}

// FUNCTION: 0x00A21F20
void* ::Renderer::ThreadedGraphicsDriver::CreateDefaultSwapChain()
{
    void* d = wrappedDriver;
    typedef void* (__thiscall *Slot4)(void*);
    Slot4 f = (Slot4)(*(void***)d)[4];
    return f(d);
}
