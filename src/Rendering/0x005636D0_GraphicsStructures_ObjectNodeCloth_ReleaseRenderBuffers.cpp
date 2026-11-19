namespace Graphics {
class SubmitDriver {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void ReleaseBuffer(void* buffer);
};
void* __cdecl GetSubmitDriver();
}

namespace GraphicsStructures {

class ObjectNodeCloth {
public:
    void ReleaseRenderBuffers();
private:
    int pad0[0x488 / 4];
    void* vertexBuffer;
    void* indexBuffer;
};

}

// FUNCTION: 0x005636D0
void GraphicsStructures::ObjectNodeCloth::ReleaseRenderBuffers()
{
    Graphics::SubmitDriver* driver = static_cast<Graphics::SubmitDriver*>(Graphics::GetSubmitDriver());
    if (vertexBuffer != 0) {
        driver->ReleaseBuffer(vertexBuffer);
        vertexBuffer = 0;
    }
    if (indexBuffer != 0) {
        driver->ReleaseBuffer(indexBuffer);
        indexBuffer = 0;
    }
}
