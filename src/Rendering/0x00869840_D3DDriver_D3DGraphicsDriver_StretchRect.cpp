#include <d3d9.h>
namespace D3DDriver {
class D3DRenderTarget {
public:
 virtual ~D3DRenderTarget(); virtual void vf04(); virtual void vf08(); virtual void BindAsRenderTarget(int,bool,bool); virtual void MarkUnbound(); virtual void SaveToFile(); virtual void vf18(); virtual IDirect3DSurface9* vf1C();
};
class D3DGraphicsDriver {
public:
 int pad0[0xd0/4]; int samplerStateValueTable[11]; int pad1; IDirect3DDevice9* device;
 void StretchRect(D3DRenderTarget*, D3DRenderTarget*, const RECT*, const RECT*, int);
};
}
// FUNCTION: 0x00869840
void D3DDriver::D3DGraphicsDriver::StretchRect(D3DRenderTarget* src, D3DRenderTarget* dst, const RECT* srcRect, const RECT* dstRect, int filter)
{
 device->StretchRect(src->vf1C(), srcRect, dst->vf1C(), dstRect, (D3DTEXTUREFILTERTYPE)samplerStateValueTable[filter]);
}
