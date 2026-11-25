// Candidate for 0x00A22040 ::Renderer::ThreadedGraphicsDriver::GetDisplaySettings.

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
    void* GetDisplaySettings(void* out);
};

}

// FUNCTION: 0x00A22040
void* ::Renderer::ThreadedGraphicsDriver::GetDisplaySettings(void* out)
{
    typedef void (__thiscall *SlotFn)(void*, void*);
    void* d = wrappedDriver;
    SlotFn f = (SlotFn)(*(void***)d)[6];
    f(d, out);
    return out;
}
