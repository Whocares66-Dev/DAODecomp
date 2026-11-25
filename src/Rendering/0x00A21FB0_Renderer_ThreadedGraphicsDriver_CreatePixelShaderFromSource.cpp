// Candidate for 0x00A21FB0 ::Renderer::ThreadedGraphicsDriver::vfunction32.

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
    void* vfunction32();
};
}

// FUNCTION: 0x00A21FB0
void* ::Renderer::ThreadedGraphicsDriver::vfunction32()
{
    typedef void* (__thiscall *Slot32)(void*);
    void* d = wrappedDriver;
    Slot32 f = (Slot32)(*(void***)d)[32];
    return f(d);
}
