namespace D3DDriver {
class D3DUmbraRenderer {
public:
    virtual ~D3DUmbraRenderer();
};

class D3DGraphicsDriver {
public:
    int pad0[0x736C / 4];
    D3DUmbraRenderer* umbraRenderer;
    void DestroyUmbraRenderer(void* renderer);
};
}

// FUNCTION: 0x00869D40
void D3DDriver::D3DGraphicsDriver::DestroyUmbraRenderer(void* renderer)
{
    delete umbraRenderer;
    umbraRenderer = 0;
}
