namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
    virtual void vfunction70(void *object, int value);
};
}

class GraphicsObject {
public:
    virtual ~GraphicsObject();
    virtual void slot1();
    virtual void slot2(int value);
};

// FUNCTION: 0x0053A870
void Graphics::GraphicsDriver::vfunction70(void *object, int value)
{
    ((GraphicsObject *)object)->slot2(value);
}
