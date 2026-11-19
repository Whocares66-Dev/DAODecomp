// Candidate for 0x0053AA80 Graphics::GraphicsDriver::SetRenderTargetTexture.

class RenderTargetStandIn {
public:
    virtual ~RenderTargetStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(int stage, int flagA, int flagB);
    int pad0[4];
    unsigned int flags14;
};

namespace Graphics {

class GraphicsDriver {
public:
    void SetRenderTargetTexture(void *texture, int stage, int flagA, int flagB);
};

}

// FUNCTION: 0x0053AA80
void Graphics::GraphicsDriver::SetRenderTargetTexture(void *texture, int stage, int flagA, int flagB)
{
    RenderTargetStandIn *t = (RenderTargetStandIn *)texture;
    t->slot3(stage, flagA, flagB);
    t->flags14 |= 0x100;
}
