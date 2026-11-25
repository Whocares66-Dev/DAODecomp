// Candidate for 0x00A220E0 ::Renderer::ThreadedGraphicsDriver::SetSamplerStateUnchecked.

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
    void SetSamplerStateUnchecked(int sampler, int state, int value);
};
}

// FUNCTION: 0x00A220E0
void ::Renderer::ThreadedGraphicsDriver::SetSamplerStateUnchecked(int sampler, int state, int value)
{
    if (sampler != 0) {
        typedef void (__thiscall *SlotFn)(void*, int, int, int);
        void* d = this;
        SlotFn f = (SlotFn)(*(void***)d)[41];
        f(d, sampler, state, value);
    }
}
