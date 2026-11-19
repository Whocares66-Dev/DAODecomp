namespace D3DDriver {
class D3DStateCache {
public:
    void SetTexture(int stage, void* texture, bool force);
};

class D3DGraphicsDriver {
public:
    int pad0[0x1ac / 4];
    D3DStateCache stateCache;
    void SetTexture(void* texture, int stage);
};
}

class TextureStandIn {
public:
    virtual ~TextureStandIn();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3(int stage);
};

// FUNCTION: 0x00869890
void D3DDriver::D3DGraphicsDriver::SetTexture(void* texture, int stage)
{
    if (texture != 0) {
        ((TextureStandIn*)texture)->slot3(stage);
        return;
    }
    stateCache.SetTexture(stage, 0, false);
}
