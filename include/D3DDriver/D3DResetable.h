#pragma once
#include <d3d9.h>

namespace D3DDriver
{
class D3DGraphicsDriver;
// The reset subobject is 12 bytes; resource handles belong to its derived
// classes.
class D3DResetable
{
  public:
    D3DResetable(D3DGraphicsDriver *driver);
    virtual ~D3DResetable() = 0;
    virtual void ReleaseForReset(IDirect3DDevice9 *device);
    virtual void OnDeviceReset(IDirect3DDevice9 *) = 0;
    virtual void OnDeviceLost(IDirect3DDevice9 *device) = 0;
    virtual bool IsLost();
    D3DGraphicsDriver *driver;
    bool lost;
    bool registered;
};
} // namespace D3DDriver
