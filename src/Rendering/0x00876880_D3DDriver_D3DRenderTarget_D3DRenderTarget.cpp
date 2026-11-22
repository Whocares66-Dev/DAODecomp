#include <windows.h>

namespace std { template<class K, class V> struct map { V& operator[](const K&); }; }

#include <d3d9.h>

namespace Graphics { class IViewport {
public:
    virtual void vf00();
    virtual void Set(int a, int b, int w, int h, float c, float d);
}; }

class D3DStateObj {
public:
    virtual void vf00();  virtual void vf04();  virtual void vf08();  virtual void vf0C();
    virtual void vf10();  virtual void vf14();  virtual void vf18();  virtual void vf1C();
    virtual void vf20();  virtual void vf24();  virtual void vf28();  virtual void vf2C();
    virtual void vf30();  virtual void vf34();  virtual void vf38();  virtual void vf3C();
    virtual void vf40();  virtual void vf44();  virtual void vf48();  virtual void vf4C();
    virtual void vf50();  virtual void vf54();  virtual void vf58();  virtual void vf5C();
    virtual void vf60();  virtual void vf64();  virtual void vf68();  virtual void vf6C();
    virtual void vf70();  virtual void vf74();  virtual void vf78();  virtual void vf7C();
    virtual void vf80();  virtual void vf84();  virtual void vf88();  virtual void vf8C();
    virtual void vf90();  virtual void vf94();  virtual void vf98();  virtual void vf9C();
    virtual void vfA0();  virtual void vfA4();  virtual void vfA8();  virtual void vfAC();
    virtual void vfB0();  virtual void vfB4();  virtual void vfB8();  virtual void vfBC();
    virtual void __stdcall vfC0(void* out);
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4 - 1];
    D3DStateObj* state;   // +0x100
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
    virtual void* vf3C();
};

class D3DTexture2D {
public:
    int pad0[1];
};

namespace General {
class Token {
public:
    virtual ~Token();
    virtual void vf04();
    virtual void vf08();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class RenderTarget : public General::Token, public IMemoryFootprint {
public:
    RenderTarget() : viewport(0), flags(0), width(0), height(0) {}
    virtual void BindAsRenderTarget(int index, bool colour, bool depth) = 0;
    virtual void MarkUnbound() = 0;
    virtual void SaveToFile() = 0;
    virtual void vf18() = 0;
    float unk8;
    float unkC;
    void* viewport;
    unsigned int flags;
    int width;
    int height;
};
}

namespace D3DDriver {
class D3DResetable {
public:
    D3DResetable(D3DGraphicsDriver* driver);
    ~D3DResetable();
    virtual void vf00() = 0;
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset(int* target) = 0;
    virtual void OnDeviceLost(int unused) = 0;
    virtual void IsLost();
    D3DGraphicsDriver* driver;
    bool lost;
    bool registered;
};

class D3DRenderTarget : public Graphics::RenderTarget, public D3DResetable {
public:
    D3DRenderTarget(IDirect3DSurface9* colour, IDirect3DSurface9* depth, bool sharesDepth,
                    D3DGraphicsDriver* driver, int face, D3DTexture2D* texture, unsigned char flag);
    virtual ~D3DRenderTarget();
    virtual void BindAsRenderTarget(int, bool, bool);
    virtual void MarkUnbound();
    virtual void SaveToFile();
    virtual void vf18();
    virtual void GetMemoryFootprint(int*, int*);
    virtual void vf00();
    virtual void OnDeviceReset(int*);
    virtual void OnDeviceLost(int);
    int level;
    unsigned int depthFormat;
    int face;
    D3DTexture2D* texture;
    unsigned char field_0x3C;
    bool isBackBuffer;
    IDirect3DSurface9* colorSurface;
    IDirect3DSurface9* depthSurface;
    int backBufferIndex;
    int unk4C;
    unsigned char field_0x50;
    bool depthSurfaceNotOwned;
    char pad52[2];
    int unk54;
};
}

// FUNCTION: 0x00876880
D3DDriver::D3DRenderTarget::D3DRenderTarget(IDirect3DSurface9* colour, IDirect3DSurface9* depth, bool sharesDepth,
                                            D3DGraphicsDriver* drv, int face_, D3DTexture2D* tex, unsigned char flag)
    : Graphics::RenderTarget(), D3DResetable(drv), level((unk8 = -1.0f, unkC = -1.0f, face_)), texture(tex), field_0x50(flag), depthSurfaceNotOwned(sharesDepth)
{
    field_0x3C = 1;
    isBackBuffer = false;
    backBufferIndex = -1;
    unk4C = 0;
    unk54 = 0;
    colorSurface = colour;
    depthSurface = depth;
    if (colour != 0) {
        flags |= 4;
    }
    if (depth != 0) {
        D3DSURFACE_DESC desc;
        depth->GetDesc(&desc);
        int fmt = desc.Format;
        if (fmt == 0x49 || fmt == 0x4b || fmt == 0x4f || fmt == 0x53) {
            flags |= 1;
        }
        if (fmt == 0x46 || fmt == 0x47 || fmt == 0x49 || fmt == 0x4b || fmt == 0x4d ||
            fmt == 0x4f || fmt == 0x52 || fmt == 0x53 || fmt == 0x50) {
            flags |= 2;
        }
        depthFormat = fmt;
    }
    D3DSURFACE_DESC cdesc;
    colorSurface->GetDesc(&cdesc);
    width = cdesc.Width;
    height = cdesc.Height;
    viewport = this->driver->vf3C();
    int out[6];
    this->driver->state->vfC0(out);
    ((Graphics::IViewport*)viewport)->Set(out[0], out[1], width, height, *(float*)&out[4], *(float*)&out[5]);
}
