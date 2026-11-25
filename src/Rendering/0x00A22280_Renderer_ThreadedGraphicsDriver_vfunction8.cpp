namespace Graphics {

class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
};

}

namespace Renderer {

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    void* commandRing;
    void vfunction8();
};

}

// FUNCTION: 0x00A22280
void ::Renderer::ThreadedGraphicsDriver::vfunction8()
{
    ((Graphics::GraphicsDriver *)wrappedDriver)->vfunction8();
}
