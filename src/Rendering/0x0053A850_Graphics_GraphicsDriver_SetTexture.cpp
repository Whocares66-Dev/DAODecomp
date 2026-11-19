namespace Graphics {
class GraphicsDriver {
public:
    virtual ~GraphicsDriver();
    virtual void SetTexture(void *texture, int stage);
};
}

class TextureStandIn {
public:
    virtual ~TextureStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(int stage);
};

// FUNCTION: 0x0053A850
void Graphics::GraphicsDriver::SetTexture(void *texture, int stage)
{
    ((TextureStandIn *)texture)->slot3(stage);
}
