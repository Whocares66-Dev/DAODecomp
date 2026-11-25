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
    void* CreatePixelShaderFromBytecode(void* bytecode);
};

// stand-in for the wrapped driver: slots 0..32 are other virtuals, slot 33 = CreatePixelShaderFromBytecode
class WrappedDriver {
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
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void* CreatePixelShaderFromBytecode(void* bytecode);
};
}

// FUNCTION: 0x00A21FA0
void* ::Renderer::ThreadedGraphicsDriver::CreatePixelShaderFromBytecode(void* bytecode)
{
    return ((WrappedDriver*)wrappedDriver)->CreatePixelShaderFromBytecode(bytecode);
}
