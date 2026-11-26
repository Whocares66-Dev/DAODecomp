#include "D3DDriver/D3DRenderTarget.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include <d3d9.h>
#include <windows.h>
#include <string.h>
#include "D3DDriver/D3DStateCache.h"  // verified class header (tools/adopt.py)

namespace D3DDriver {
class D3DTextureBacking { public: virtual IDirect3DTexture9* GetSurface(); };
class D3DTexture { public: virtual void vf0(); virtual int IsReady(); virtual void vf2(); virtual void vf3(); virtual int GetWidth(); virtual int GetHeight(); char pad[0x28]; D3DTextureBacking backing; };

}

struct IDirect3DDevice9;

struct DisplayParams {
    int v[18];
};

namespace D3DDriver {

class D3DGraphicsDriverManager {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual bool FindBestCreationParameters(DisplayParams* in, DisplayParams* out, int* t, HWND hwnd, void* drv, int one);
};

}

// From src/Rendering/0x008696E0_D3DDriver_D3DGraphicsDriver_CreateTextureRenderTarget.cpp
// FUNCTION: 0x008696E0
Graphics::RenderTarget* D3DDriver::D3DGraphicsDriver::CreateTextureRenderTarget(void* tex_, int depthMode, int formatIndex)
{
    D3DTexture* tex = (D3DTexture*)tex_;
 if (!tex) return 0;
 if (tex->IsReady() != 1) return 0;
 IDirect3DTexture9* texture = tex->backing.GetSurface();
 IDirect3DSurface9* surf = 0;
 if (texture->GetSurfaceLevel(0, &surf) < 0) return 0;
 IDirect3DSurface9* depth = 0;
 switch (depthMode) {
 case 1: {
  device->GetDepthStencilSurface(&depth);
  D3DSURFACE_DESC desc;
  depth->GetDesc(&desc);
  if (desc.MultiSampleType != 0) { depth->Release(); depth = 0; }
 break; }
 case 2: {
  int w = tex->GetWidth(); int h = tex->GetHeight();
  D3DFORMAT fmt = s_formatToD3D[formatIndex];
  if (device->CreateDepthStencilSurface(w,h,fmt,D3DMULTISAMPLE_NONE,0,TRUE,&depth,0) < 0) depth = 0;
 break; }
 default: depth = 0; break;
 }
 D3DRenderTarget* rt = new D3DRenderTarget(surf,depth,depthMode != 2,this,0,(D3DDriver::D3DTexture2D *)(tex),0);
 rt->unk54 = depthMode;
 return (Graphics::RenderTarget*)rt;
}

// From src/Rendering/0x0086ADF0_D3DDriver_D3DGraphicsDriver_SetDisplayMode.cpp
// FUNCTION: 0x0086ADF0
bool D3DDriver::D3DGraphicsDriver::SetDisplayMode(int* width, int* height, bool windowed)
{
    this->windowed = windowed;
    DisplayParams copy = *(DisplayParams*)parameterCopy;
    int t[15];
    t[0] = 1;
    t[2] = 1;
    t[3] = 0;
    t[6] = 0;
    t[13] = 0;
    t[14] = 0;
    copy.v[12] = windowed;
    copy.v[4] = *width;
    t[1] = 2;
    t[4] = 2;
    t[7] = 2;
    t[8] = 2;
    t[9] = 2;
    t[10] = 2;
    t[11] = 2;
    t[12] = 2;
    t[5] = 2;
    copy.v[5] = *height;
    bool result = manager->FindBestCreationParameters(&copy, &copy, t, hwnd, this, 1);
    *width = copy.v[4];
    *height = copy.v[5];
    HWND desk = GetDesktopWindow();
    RECT rc;
    GetClientRect(desk, &rc);
    SetWindowPos(hwnd, (HWND)-2,
                 (rc.right - *width - rc.left) / 2,
                 (rc.bottom - *height - rc.top) / 2,
                 0, 0, 1);
    stateCache.Reset(this);
    UpdateAspectCorrection();
    return result;
}
