namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
};
}

namespace Renderer {

class WrappedGraphicsDriver {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void* CreateIndexStream(int a1, int a2, int a3, int a4);
};

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    void* commandRing;
    void* CreateIndexStream(int a1, int a2, int a3, int a4);
};

}

// FUNCTION: 0x00A21F50
void* ::Renderer::ThreadedGraphicsDriver::CreateIndexStream(int a1, int a2, int a3, int a4)
{
    return ((Renderer::WrappedGraphicsDriver*)wrappedDriver)->CreateIndexStream(a1, a2, a3, a4);
}
