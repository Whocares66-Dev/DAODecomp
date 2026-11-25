namespace Graphics {

class GraphicsDriver {
public:
    virtual ~GraphicsDriver() {}
    virtual void* Slot1();
    virtual void* Slot2();
    virtual void* Slot3();
    virtual void* Slot4();
    virtual void* Slot5();
    virtual void* Slot6();
    virtual void* Slot7();
    virtual void* Slot8();
    virtual void* Slot9();
    virtual void* Slot10();
    virtual void* Slot11();
    virtual void* Slot12();
    virtual void* Slot13();
    virtual void* Slot14();
    virtual void* Slot15();
    virtual void* Slot16();
    virtual void* Slot17();
    virtual void* Slot18();
    virtual void* Slot19();
    virtual void* Slot20();
    virtual void* Slot21();
    virtual void* Slot22();
    virtual void* Slot23();
    virtual void* Slot24();
    virtual void* Slot25();
    virtual void* Slot26();
    virtual void* Slot27();
    virtual void* Slot28();
    virtual void* Slot29();
    virtual void* Slot30();
    virtual void* Slot31();
    virtual void* Slot32();
    virtual void* Slot33();
    virtual void* Slot34();
    virtual void* Slot35();
    virtual void* Slot36();
    virtual void* Slot37();
    virtual void* Slot38();
    virtual void* Slot39();
    virtual void* Slot40();
    virtual void* Slot41();
    virtual void* CreateViewport();
};

}

namespace Renderer {
class GraphicsCommandRing;

class ThreadedGraphicsDriver : public Graphics::GraphicsDriver {
public:
    virtual ~ThreadedGraphicsDriver() throw();
    void* wrappedDriver;
    GraphicsCommandRing* commandRing;
    int vfunction42();
};

}

// stand-in for the wrapped driver: slot 42 (0xA8) is the one forwarded to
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
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual int vfunction42();
};

// FUNCTION: 0x00A22110
int ::Renderer::ThreadedGraphicsDriver::vfunction42()
{
    return ((WrappedDriver*)wrappedDriver)->vfunction42();
}
