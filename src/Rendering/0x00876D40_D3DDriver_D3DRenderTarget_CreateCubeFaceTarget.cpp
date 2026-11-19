class IDirect3DSurface9;

class IDirect3DCubeTexture9 {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual long __stdcall GetCubeMapSurface(int face, unsigned int level, IDirect3DSurface9** out);
};

class CubeSurfaceHolder {
public:
    virtual IDirect3DCubeTexture9* Get();
};

class IDirect3DDevice9 {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual long __stdcall CreateDepthStencilSurface(unsigned int w, unsigned int h, unsigned int fmt, unsigned int ms, unsigned int msq, int discard, IDirect3DSurface9** surf, void** shared);
};

namespace D3DDriver {

class D3DTextureCubeMap {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual int vf1C();
    int pad0[8];
    CubeSurfaceHolder holder;   // +0x24
    void CreateDeviceTexture(IDirect3DDevice9* device, int, int);
};

class D3DRenderTarget {
public:
    int pad0[5];
    unsigned int flags;         // +0x14
    int pad1[5];
    int level;                  // +0x2C
    unsigned int depthFormat;   // +0x30
    int face;                   // +0x34
    D3DTextureCubeMap* texture; // +0x38
    int pad2;
    IDirect3DSurface9* colorSurface;  // +0x40
    IDirect3DSurface9* depthSurface;  // +0x44
    void CreateCubeFaceTarget(IDirect3DDevice9* device);
};

}

// FUNCTION: 0x00876D40
void D3DDriver::D3DRenderTarget::CreateCubeFaceTarget(IDirect3DDevice9* device)
{
    int w = texture->vf1C();
    int h = texture->vf1C();
    unsigned int t = flags >> 1;
    bool a = (t & 1) != 0;
    bool b = (flags & 1) != 0;
    if (a || b) {
        device->CreateDepthStencilSurface(w, h, depthFormat, 0, 0, 1, &depthSurface, 0);
    }
    texture->CreateDeviceTexture(device, w, h);
    IDirect3DCubeTexture9* cube = texture->holder.Get();
    IDirect3DSurface9* s = 0;
    cube->GetCubeMapSurface(face, level, &s);
    colorSurface = s;
}
