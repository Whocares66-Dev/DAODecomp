// stand-in for the wrapped driver: slots 0..45 other virtuals, slot 46 = CreateVolumeTextureFromMemory
class WrappedDriver {
public:
    virtual void* v0();
    virtual void* v1();
    virtual void* v2();
    virtual void* v3();
    virtual void* v4();
    virtual void* v5();
    virtual void* v6();
    virtual void* v7();
    virtual void* v8();
    virtual void* v9();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
    virtual void* v19();
    virtual void* v20();
    virtual void* v21();
    virtual void* v22();
    virtual void* v23();
    virtual void* v24();
    virtual void* v25();
    virtual void* v26();
    virtual void* v27();
    virtual void* v28();
    virtual void* v29();
    virtual void* v30();
    virtual void* v31();
    virtual void* v32();
    virtual void* v33();
    virtual void* v34();
    virtual void* v35();
    virtual void* v36();
    virtual void* v37();
    virtual void* v38();
    virtual void* v39();
    virtual void* v40();
    virtual void* v41();
    virtual void* v42();
    virtual void* v43();
    virtual void* v44();
    virtual void* v45();
    virtual void* CreateVolumeTextureFromMemory(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
};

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
    WrappedDriver* wrappedDriver;
    GraphicsCommandRing* commandRing;
    void* CreateVolumeTextureFromMemory(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8);
};
}

// FUNCTION: 0x00A22010
void* ::Renderer::ThreadedGraphicsDriver::CreateVolumeTextureFromMemory(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8)
{
    return wrappedDriver->CreateVolumeTextureFromMemory(a1, a2, a3, a4, a5, a6, a7, a8);
}
