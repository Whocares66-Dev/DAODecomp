namespace General {
class Token {
public:
    virtual ~Token();
    virtual int vf04();
    virtual int vf08();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class RenderTarget : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual ~RenderTarget();
    virtual int vf04();
    virtual int vf08();
    virtual void BindAsRenderTarget() = 0;
    virtual void MarkUnbound() = 0;
    virtual void SaveToFile() = 0;
    virtual void vf18() = 0;
    virtual void vf1C();
    virtual void vf20();
    int pad0[2];
    void* viewport;
    unsigned int flags;
    int width;
    int height;
    int pad1[3];
    unsigned int depthFormat;
    int pad2;
    void* texture;
    int pad3;
    void* colorSurface;
    void* depthSurface;
    int backBufferIndex;
    int pad4[2];
    char pad5;
    bool depthSurfaceNotOwned;
};
}

namespace D3DDriver {
class D3DResetable {
public:
    virtual void vf00() = 0;
    virtual void ReleaseForReset();
    virtual void OnDeviceReset() = 0;
    virtual void OnDeviceLost() = 0;
    virtual void IsLost();
};

class D3DRenderTarget : public Graphics::RenderTarget, public D3DDriver::D3DResetable {
public:
    virtual ~D3DRenderTarget();
    virtual void BindAsRenderTarget();
    virtual void MarkUnbound();
    virtual void SaveToFile();
    virtual void vf18();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void OnDeviceReset();
    virtual void OnDeviceLost();
};
}

// FUNCTION: 0x00876E90
void D3DDriver::D3DRenderTarget::GetMemoryFootprint(int* a, int* b)
{
    *a = 0x58;
    if (depthSurfaceNotOwned) {
        *b = 0;
        return;
    }
    *b = vf04() * vf08() * 4;
}
