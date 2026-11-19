namespace Graphics {

class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
    virtual int vfunction68(void *object);
};

}

class GraphicsObject {
public:
    virtual ~GraphicsObject();
    virtual void slot1();
    virtual int slot2();
};

// FUNCTION: 0x0053A820
int Graphics::GraphicsDriver::vfunction68(void *object)
{
    return ((GraphicsObject *)object)->slot2();
}
