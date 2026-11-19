#include <windows.h>

class IDirect3DTexture9 {
public:
    virtual long __stdcall QueryInterface(void* riid, void** out);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};

namespace General {
class Token {
public:
    virtual ~Token();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class Texture2D : public General::Token, public IMemoryFootprint {
public:
    virtual ~Texture2D();
    int pad0[9];
};
}

namespace D3DDriver {
class D3DTextureMixIn {
public:
    virtual void GetTechnique() = 0;
    virtual void vf04() = 0;
    ~D3DTextureMixIn() {}
    int pad0[2];
};

class D3DResetable {
public:
    virtual void vf00() = 0;
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset(int* target) = 0;
    virtual void OnDeviceLost(int unused) = 0;
    ~D3DResetable();
    int pad0[4];
};

class D3DTexture2D : public Graphics::Texture2D, public D3DTextureMixIn, public D3DResetable {
public:
    virtual ~D3DTexture2D();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void GetTechnique();
    virtual void vf04();
    virtual void vf00();
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset(int* target);
    virtual void OnDeviceLost(int unused);
    IDirect3DTexture9* deviceTexture;
};
}

// FUNCTION: 0x00874E60
D3DDriver::D3DTexture2D::~D3DTexture2D()
{
    if (deviceTexture != 0) {
        deviceTexture->Release();
        deviceTexture = 0;
    }
}
