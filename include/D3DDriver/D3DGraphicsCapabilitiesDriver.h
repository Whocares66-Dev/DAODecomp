#pragma once
#include "D3DDriver/D3DResetable.h"
#include <d3d9.h>
#include <Graphics/GraphicsCapabilitiesDriver.h>
namespace D3DDriver
{
class D3DGraphicsDriver;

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
    virtual void OnDeviceLost(IDirect3DDevice9 *device);
    D3DCAPS9 caps;                 // +0x28
    unsigned char capsInitialized; // +0x158
    void Initialize(const D3DCAPS9 *c);
};
} // namespace D3DDriver
