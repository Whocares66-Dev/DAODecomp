class GraphicsObjectStandIn {
public:
    virtual ~GraphicsObjectStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10(int arg);
};

namespace Graphics {

class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
    void vfunction69(void *object, int arg);
};

}

// FUNCTION: 0x0053A830
void Graphics::GraphicsDriver::vfunction69(void *object, int arg)
{
    ((GraphicsObjectStandIn *)object)->slot10(arg);
}
