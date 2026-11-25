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
    void* CreateViewport();
};
}

// FUNCTION: 0x00A21F30
void* ::Renderer::ThreadedGraphicsDriver::CreateViewport()
{
    return ((Graphics::GraphicsDriver*)wrappedDriver)->CreateViewport();
}
