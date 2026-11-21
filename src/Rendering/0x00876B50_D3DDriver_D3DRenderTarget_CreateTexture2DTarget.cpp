#include <d3d9.h>
namespace Graphics {
class IViewport { public: virtual ~IViewport(); virtual void Set(int,int,unsigned,unsigned,float,float); virtual void Apply(); virtual int vf0C(); virtual int vf10(); virtual void vf14(); virtual void vf18(); virtual float vf1C(); virtual float vf20(); };
}
namespace D3DDriver {
class D3DTexture2D {
public:
 virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual unsigned vf10(); virtual unsigned vf14();
 int pad0[10];
 class TextureHolder { public: virtual IDirect3DTexture9* Get(); } holder;
 void CreateDeviceTexture(IDirect3DDevice9*, int, int);
};
class Caps { public: int pad0[4]; unsigned w,h; };
class D3DRenderTargetData { public: int pad0[0x12c/4]; Caps* caps; };

class D3DRenderTarget { public:
 void CreateTexture2DTarget(IDirect3DDevice9*);
 int pad0[2]; float fA,fB; Graphics::IViewport* viewport; unsigned flags,width,height; IDirect3DSurface9* unk20; D3DRenderTargetData* data; int pad1; unsigned level; D3DFORMAT depthFormat; int face; D3DTexture2D* texture; int pad2; IDirect3DSurface9* colorSurface; IDirect3DSurface9* depthSurface; int pad3[2]; unsigned char mode50; char pad4[3]; int mode54;
};
}
// FUNCTION: 0x00876B50
void D3DDriver::D3DRenderTarget::CreateTexture2DTarget(IDirect3DDevice9* dev) {
 unsigned w = texture->vf10();
 unsigned h = texture->vf14();
 if (fA > 0.0f) w = (unsigned)(data->caps->w * fA);
 if (fB > 0.0f) h = (unsigned)(data->caps->h * fB);
 if (mode54 == 1) {
  IDirect3DSurface9* ds = 0;
  dev->GetDepthStencilSurface(&ds);
  D3DSURFACE_DESC desc;
  ds->GetDesc(&desc);
  if (desc.MultiSampleType != D3DMULTISAMPLE_NONE) { ds->Release(); ds = 0; }
  depthSurface = ds;
  if (ds) flags |= 2; else flags &= ~2u;
 } else {
  unsigned t = flags >> 1;
  bool a = (t & 1) != 0;
  bool b = (flags & 1) != 0;
  if (a || b) {
  if (mode50 != 1) dev->CreateDepthStencilSurface(w,h,depthFormat,D3DMULTISAMPLE_NONE,0,TRUE,&depthSurface,0);
  else dev->GetDepthStencilSurface(&depthSurface);
 }
 }
 texture->CreateDeviceTexture(dev,w,h);
 IDirect3DTexture9* tex = texture->holder.Get();
 IDirect3DSurface9* out = 0;
 tex->GetSurfaceLevel(level,&out);
 width=w; height=h;
 Graphics::IViewport* vp = viewport;
 if (vp) vp->Set(vp->vf0C(),vp->vf10(),w,h,vp->vf1C(),vp->vf20());
 colorSurface=out;
}
