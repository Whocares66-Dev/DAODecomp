#include "D3DDriver/D3DRenderTarget.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include <d3d9.h>

// FUNCTION: 0x00869840
void D3DDriver::D3DGraphicsDriver::StretchRect(void* src, void* dst, const tagRECT* srcRect, const tagRECT* dstRect, int filter)
{
    device->StretchRect(((D3DRenderTarget*)src)->vf1C(), srcRect, ((D3DRenderTarget*)dst)->vf1C(), dstRect, (D3DTEXTUREFILTERTYPE)samplerStateValueTable[filter]);
}
