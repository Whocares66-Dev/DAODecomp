#pragma once
#include <d3d9.h>
namespace D3DDriver { class D3DGraphicsDriver; }
namespace Graphics {
class GraphicsCapabilitiesDriver {
public:
    GraphicsCapabilitiesDriver() { unk0C = 0x1000; unk08 = 0x1000; unk04 = 0x1000; gpuCount = 1; vendor = 2; unk14 = 0; }
    virtual ~GraphicsCapabilitiesDriver() {}
    virtual void vf04() = 0;
    virtual bool IsShaderModel(unsigned int) = 0;
    virtual bool SupportsShaderModel(unsigned int) = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    int unk04, unk08, unk0C, gpuCount;
    unsigned char unk14, pad15[3];
    int vendor;
};
}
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

