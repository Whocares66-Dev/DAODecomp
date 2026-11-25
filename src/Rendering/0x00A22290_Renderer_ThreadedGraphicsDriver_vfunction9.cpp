// Candidate for 0x00A22290 ::Renderer::ThreadedGraphicsDriver::vfunction9.

namespace Graphics {

class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};

class WrappedGraphicsDriver {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
};

}

namespace Renderer {

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void vfunction9();
    void* wrappedDriver;
    void* commandRing;
};

}

// FUNCTION: 0x00A22290
void ::Renderer::ThreadedGraphicsDriver::vfunction9()
{
    ((Graphics::WrappedGraphicsDriver *)wrappedDriver)->vfunction9();
}
