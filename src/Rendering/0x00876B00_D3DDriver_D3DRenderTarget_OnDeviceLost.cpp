namespace D3DDriver {

class IDirect3DSurface9 {
public:
    virtual long __stdcall QueryInterface(const void* riid, void** ppv);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

class D3DResetable {
public:
    virtual void vf00();
    virtual void ReleaseForReset();
    virtual void OnDeviceReset();
    virtual void OnDeviceLost(int unused);
    virtual void IsLost();
};

class D3DTexture2D {
public:
    int pad0[14];
    D3DResetable resetable;   // +0x38
};

class D3DRenderTarget {
public:
    void OnDeviceLost(int unused);
    int pad0[2];
    bool lost;                  // +0x8
    bool registered;            // +0x9
    unsigned short unkA;        // +0xA
    int unkC;                   // +0xC
    int unk10;                  // +0x10
    int unk14;                  // +0x14
    D3DTexture2D* texture;      // +0x18
    unsigned char unk1C;        // +0x1C
    bool isBackBuffer;          // +0x1D
    IDirect3DSurface9* colorSurface;  // +0x20
    IDirect3DSurface9* depthSurface;  // +0x24
};

}

// FUNCTION: 0x00876B00
void D3DDriver::D3DRenderTarget::OnDeviceLost(int unused)
{
    lost = true;
    if (colorSurface != 0) {
        colorSurface->Release();
        colorSurface = 0;
    }
    if (depthSurface != 0) {
        depthSurface->Release();
        depthSurface = 0;
    }
    if (!isBackBuffer && texture != 0) {
        texture->resetable.OnDeviceLost(unused);
    }
}
