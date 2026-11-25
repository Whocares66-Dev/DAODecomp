// Candidate for 0x00A21F10 ::Renderer::ThreadedGraphicsDriver::CreateSwapChain.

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
    void* CreateSwapChain();
};

}

class WrappedDriver {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void* slot3();
};

// FUNCTION: 0x00A21F10
void* ::Renderer::ThreadedGraphicsDriver::CreateSwapChain()
{
    typedef void* (__thiscall *SlotFn)(void*);
    void* d = wrappedDriver;
    SlotFn f = (SlotFn)(*(void***)d)[3];
    return f(d);
}
