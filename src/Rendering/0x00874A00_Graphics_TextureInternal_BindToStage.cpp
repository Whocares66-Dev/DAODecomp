namespace D3DDriver {
class D3DStateCache {
public:
    void SetTexture(int stage, void* texture, bool force);
};
}

namespace Graphics {
class TextureSource {
public:
    virtual void* GetTexture();
    int unk4;
};

class TextureInternal {
public:
    char pad0[0x24];
    TextureSource source;
    D3DDriver::D3DStateCache* stateCache;
    void BindToStage(int stage);
};
}

// FUNCTION: 0x00874A00
void Graphics::TextureInternal::BindToStage(int stage) {
    stateCache->SetTexture(stage, source.GetTexture(), false);
}
