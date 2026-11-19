namespace D3DDriver {
class D3DStateCache {
public:
    void SetTexture(int stage, void* texture);
};
}

namespace Graphics {
class Embedded {
public:
    virtual void* Get(int flag);
    int unk4;
};

class TextureInternal {
public:
    int pad0[9];
    Embedded emb24;
    D3DDriver::D3DStateCache* stateCache;
    void BindToStageIfValid(int stage);
};
}

// FUNCTION: 0x00874A60
void Graphics::TextureInternal::BindToStageIfValid(int stage) {
    if (stage >= 0) {
        void* texture = emb24.Get(0);
        stateCache->SetTexture(stage, texture);
    }
}
