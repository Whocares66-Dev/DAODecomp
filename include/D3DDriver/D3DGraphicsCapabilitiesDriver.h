#pragma once
#include <d3d9.h>
#include <Graphics/GraphicsCapabilitiesDriver.h>
namespace D3DDriver { class D3DGraphicsDriver; }
namespace D3DDriver {
class D3DGraphicsDriver { public: char pad[0x100]; IDirect3DDevice9* device; };
class D3DResetable {
public:
    D3DResetable(D3DGraphicsDriver* driver);
    virtual ~D3DResetable();
    virtual void ReleaseForReset();
    virtual void OnDeviceReset(int* target) = 0;
    virtual void OnDeviceLost(int unused) = 0;
    virtual void IsLost();
    D3DGraphicsDriver* driver;
    bool lost, registered;
};
class D3DGraphicsCapabilitiesDriver : public Graphics::GraphicsCapabilitiesDriver, private D3DResetable {
public:
    D3DGraphicsCapabilitiesDriver(D3DGraphicsDriver* driver);
    virtual ~D3DGraphicsCapabilitiesDriver();
    virtual void vf04();
    virtual bool IsShaderModel(unsigned int version);
    virtual bool SupportsShaderModel(unsigned int version);
    virtual void vf10();
    virtual void vf14();
    virtual void OnDeviceReset(int* target);
    virtual void OnDeviceLost(int unused);
    union {
        D3DCAPS9 caps;
        struct { char padCaps[0xc5]; union { unsigned char vsMajorVer; unsigned char unkED; }; char padCaps2[7]; union { unsigned char psMajorVer; unsigned char unkF5; }; };
    };
    unsigned char unk158;
    void Initialize(const D3DCAPS9* c);
};
}

