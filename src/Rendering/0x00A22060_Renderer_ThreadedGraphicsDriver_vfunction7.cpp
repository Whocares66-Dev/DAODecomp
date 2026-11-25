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
    virtual int vfunction7();
};

}

namespace Renderer {

class GraphicsCommandRing;

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    virtual int vfunction7();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
};

}

// FUNCTION: 0x00A22060
int ::Renderer::ThreadedGraphicsDriver::vfunction7()
{
    return ((Graphics::GraphicsDriver *)wrappedDriver)->vfunction7();
}
