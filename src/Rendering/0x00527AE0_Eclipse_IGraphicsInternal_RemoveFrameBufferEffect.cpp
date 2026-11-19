namespace Renderer {
class Renderer {
public:
    void RemoveFrameBufferEffect(void* effect);
};
}

namespace Eclipse {
class IGraphicsInternal {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void RemoveFrameBufferEffect(void* effect);
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual Renderer::Renderer* vf60();
};
}

// FUNCTION: 0x00527AE0
void Eclipse::IGraphicsInternal::RemoveFrameBufferEffect(void* effect)
{
    vf60()->RemoveFrameBufferEffect(effect);
}
