#pragma once
// D3DDriver::D3DSwapChain: a swap chain of the D3D driver (CreateSwapChain
// 0x00869F30, CreateDefaultSwapChain 0x0086A0C0: `new` of 0x28 bytes). Bases:
// Graphics::SwapChain at +0 (vptr only) and D3DResetable at +4 (0xC bytes).
// Constructor 0x00869DA0, destructor 0x00869E60 (scalar deleting 0x00869F00).
#include <windows.h>
#include <d3d9.h>
#include "Graphics/SwapChain.h"
#include "D3DDriver/D3DResetable.h"

namespace D3DDriver
{
class D3DGraphicsDriver;

class D3DSwapChain : public Graphics::SwapChain, private D3DResetable
{
  public:
    D3DSwapChain(IDirect3DSwapChain9 *sc, D3DGraphicsDriver *drv, HWND wnd, IDirect3DSurface9 *depth,
                 bool flag); // 0x00869DA0
    virtual ~D3DSwapChain(); // 0x00869E60

    virtual bool PresentSurfaceRect(int left, int right, int top, int bottom,
                                    HWND hwndOverride); // 0x008791A0
    virtual bool Present();                             // 0x00879180
    virtual bool BindSwapSurface();                     // 0x00879210
    virtual void SaveToFile(const wchar_t *path, int format, int mode, Graphics::Rect rect,
                            ECFileAccess::ImageTextInfo *info, bool asynchronous, int deviceFormat); // 0x00879750
    virtual void OnDeviceReset(IDirect3DDevice9 *device); // D3DResetable, 0x00879260
    virtual void OnDeviceLost(IDirect3DDevice9 *device);  // D3DResetable, 0x008793F0

    IDirect3DSwapChain9 *d3dSwapChain; // +0x10
    HWND hwnd;                         // +0x14 (0 for the default chain)
    D3DGraphicsDriver *driver2;        // +0x18
    IDirect3DSurface9 *backBuffer;     // +0x1C
    IDirect3DSurface9 *depthStencil;   // +0x20
    bool hasDepthStencil;              // +0x24
    bool flag25;                       // +0x25
    char pad_0026[2];                  // +0x26
};
} // namespace D3DDriver
