namespace Graphics {
class IViewport {
public:
    virtual ~IViewport() {}
};
}

namespace D3DDriver {
class D3DViewport : public Graphics::IViewport {
public:
    virtual void Set(int x, int y, int width, int height, float minZ, float maxZ);
    virtual void Apply();
    virtual void vf0C();
    virtual void vf10();
    virtual void Get();
    virtual void vf18();
    virtual float GetY();
    virtual float GetMax();
    virtual ~D3DViewport();

    int unk4;
    int unk8;
    int unkC;
    int unk10;
    float unk14;
    float unk18;
};
}

// FUNCTION: 0x0086FE50
void D3DDriver::D3DViewport::Set(int x, int y, int width, int height, float minZ, float maxZ)
{
    unk14 = minZ;
    unk4 = x;
    unk18 = maxZ;
    unk8 = y;
    unkC = width;
    unk10 = height;
}
