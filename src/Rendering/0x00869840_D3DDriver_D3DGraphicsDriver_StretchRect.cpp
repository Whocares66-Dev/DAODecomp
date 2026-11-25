#include "D3DDriver/D3DGraphicsDriver.h"
#include <d3d9.h>
namespace D3DDriver {
class D3DRenderTarget {
public:
 virtual ~D3DRenderTarget(); virtual void vf04(); virtual void vf08(); virtual void BindAsRenderTarget(int,bool,bool); virtual void MarkUnbound(); virtual void SaveToFile(); virtual void vf18(); virtual IDirect3DSurface9* vf1C();
};

}
// FUNCTION: 0x00869840
void D3DDriver::D3DGraphicsDriver::StretchRect(void* src, void* dst, const tagRECT* srcRect, const tagRECT* dstRect, int filter)
{
    device->StretchRect(((D3DRenderTarget*)src)->vf1C(), srcRect, ((D3DRenderTarget*)dst)->vf1C(), dstRect, (D3DTEXTUREFILTERTYPE)samplerStateValueTable[filter]);
}
