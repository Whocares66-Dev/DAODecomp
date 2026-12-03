#pragma once
#include "D3DDriver/D3DResetable.h"
#include <d3d9.h>
#include <Graphics/GraphicsCapabilitiesDriver.h>
#include "D3DDriver/D3DGraphicsDriver.h"
namespace D3DDriver
{

class D3DGraphicsCapabilitiesDriver : public Graphics::GraphicsCapabilitiesDriver, private D3DResetable
{
  public:
    D3DGraphicsCapabilitiesDriver(D3DGraphicsDriver *driver);
    virtual ~D3DGraphicsCapabilitiesDriver();
    virtual bool vf04();
    virtual bool IsShaderModel(unsigned int version);
    virtual bool SupportsShaderModel(unsigned int version);
    virtual unsigned int GetMaxSimultaneousTextures();
    virtual unsigned int GetMaxAnisotropy();
    virtual void OnDeviceReset(IDirect3DDevice9 *target);
    virtual void OnDeviceLost(int unused);
    union {
        D3DCAPS9 caps;
        struct
        {
            char padCaps[0xc5];
            unsigned char vertexShaderMajorVersion;
            char padCaps2[7];
            unsigned char pixelShaderMajorVersion;
        };
    };
    unsigned char capsInitialized;
    void Initialize(const D3DCAPS9 *c);
};
} // namespace D3DDriver
