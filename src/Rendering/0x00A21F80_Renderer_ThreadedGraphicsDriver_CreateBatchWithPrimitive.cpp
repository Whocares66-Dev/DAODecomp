namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
    virtual void* unk04() { return 0; }
    virtual void* unk08() { return 0; }
    virtual void* unk0C() { return 0; }
    virtual void* unk10() { return 0; }
    virtual void* unk14() { return 0; }
    virtual void* unk18() { return 0; }
    virtual void* unk1C() { return 0; }
    virtual void* unk20() { return 0; }
    virtual void* unk24() { return 0; }
    virtual void* unk28() { return 0; }
    virtual void* unk2C() { return 0; }
    virtual void* unk30() { return 0; }
    virtual void* unk34() { return 0; }
    virtual void* unk38() { return 0; }
    virtual void* unk3C() { return 0; }
    virtual void* unk40() { return 0; }
    virtual void* unk44() { return 0; }
    virtual void* unk48() { return 0; }
    virtual void* unk4C() { return 0; }
    virtual void* unk50() { return 0; }
    virtual void* unk54() { return 0; }
    virtual void* unk58() { return 0; }
    virtual void* unk5C() { return 0; }
    virtual void* unk60() { return 0; }
    virtual void* unk64() { return 0; }
    virtual void* CreateBatchWithPrimitive(int a1, int a2, int a3, int a4, int a5, int a6, int a7) { return 0; }
};
}

namespace Renderer {
class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* CreateBatchWithPrimitive(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
    void* wrappedDriver;
};
}

// FUNCTION: 0x00A21F80
void* ::Renderer::ThreadedGraphicsDriver::CreateBatchWithPrimitive(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{
    return ((Graphics::GraphicsDriver*)wrappedDriver)->CreateBatchWithPrimitive(a1, a2, a3, a4, a5, a6, a7);
}
