// Candidate for 0x0086FE80 D3DDriver::D3DViewport::D3DViewport.

namespace Graphics {
class IViewport {
public:
    virtual ~IViewport() {}
};
}

namespace D3DDriver {
class D3DViewport : public Graphics::IViewport {
public:
    virtual void Set();
    virtual void Apply();
    virtual void vf0C();
    virtual void vf10();
    virtual void Get();
    virtual void vf18();
    virtual float GetY();
    virtual float GetMax();
    virtual ~D3DViewport();

    D3DViewport();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
};
}

// FUNCTION: 0x0086FE80
D3DDriver::D3DViewport::D3DViewport()
{
    unk4 = 0;
    unk8 = 0;
    unkC = 0;
    unk10 = 0;
    unk14 = 0;
    unk18 = 0;
}
