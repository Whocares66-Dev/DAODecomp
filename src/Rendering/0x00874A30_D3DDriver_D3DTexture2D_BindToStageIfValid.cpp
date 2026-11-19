namespace D3DDriver {

class D3DStateCache {
public:
    void SetTexture(int stage, void* texture);
};

class D3DTextureInner {
public:
    virtual void* GetDevice(bool force);
};

class D3DTexture2D {
public:
    int pad0[0x0b];
    D3DTextureInner unk2C;
    int pad1;
    D3DStateCache* stateCache;
    void BindToStageIfValid(int stage);
};

}

// FUNCTION: 0x00874A30
void D3DDriver::D3DTexture2D::BindToStageIfValid(int stage)
{
    if (stage >= 0) {
        void* texture = unk2C.GetDevice(false);
        stateCache->SetTexture(stage, texture);
    }
}
