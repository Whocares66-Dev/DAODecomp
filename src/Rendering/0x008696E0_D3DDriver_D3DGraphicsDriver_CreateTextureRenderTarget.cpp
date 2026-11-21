#include <d3d9.h>
namespace D3DDriver {
class D3DGraphicsDriver;
class D3DTextureBacking { public: virtual IDirect3DTexture9* GetSurface(); };
class D3DTexture { public: virtual void vf0(); virtual int IsReady(); virtual void vf2(); virtual void vf3(); virtual int GetWidth(); virtual int GetHeight(); char pad[0x28]; D3DTextureBacking backing; };
class D3DRenderTarget { public: D3DRenderTarget(IDirect3DSurface9*, IDirect3DSurface9*, bool, D3DGraphicsDriver*, int, D3DTexture*, int); char pad[0x54]; int unk54; };
class D3DGraphicsDriver { public: char pad[0x100]; IDirect3DDevice9* device; static D3DFORMAT s_formatToD3D[42]; D3DRenderTarget* CreateTextureRenderTarget(D3DTexture*, int, int); };
}
// FUNCTION: 0x008696E0
D3DDriver::D3DRenderTarget* D3DDriver::D3DGraphicsDriver::CreateTextureRenderTarget(D3DTexture* tex, int depthMode, int formatIndex)
{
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
 D3DRenderTarget* rt = new D3DRenderTarget(surf,depth,depthMode != 2,this,0,tex,0);
 rt->unk54 = depthMode;
 return rt;
}
