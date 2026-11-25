#include "D3DDriver/D3DGraphicsDriver.h"
#include <windows.h>
#include <d3d9.h>
namespace D3DDriver { class D3DGraphicsDriver; }
#include "D3DDriver/D3DTextureVolume.h"  // verified class header (tools/adopt.py)

namespace Graphics {

}

namespace D3DDriver {

}

// FUNCTION: 0x008694D0
Graphics::TextureVolume* D3DDriver::D3DGraphicsDriver::CreateVolumeTexture(unsigned int width, unsigned int height, unsigned int depth, unsigned int levels, unsigned int usage, int format)
{
    IDirect3DVolumeTexture9* d3dTex;
    D3DFORMAT d3dFmt = s_formatToD3D[format];
    unsigned int a = ((usage & 1) ? D3DUSAGE_DYNAMIC : 0) | ((usage & 4) ? D3DUSAGE_AUTOGENMIPMAP : 0);
    a |= (usage & 2) ? D3DUSAGE_WRITEONLY : 0;
    unsigned int b = (usage & 8) ? D3DUSAGE_RENDERTARGET : 0;
    unsigned int bits = b | a;
    device->CreateVolumeTexture(width, height, depth, levels, bits, d3dFmt, D3DPOOL_MANAGED, &d3dTex, 0);
    usage = s_formatElementSize[format];
    D3DTextureVolume* obj = new D3DTextureVolume(d3dTex, width, height, depth, levels, d3dFmt, usage, this);
    obj->SetFormat(format);
    return obj;
}

