#include "D3DDriver/D3DGraphicsDriver.h"
#include <windows.h>
#include <new>

#include <d3d9.h>
#include "D3DDriver/D3DTextureVolume.h"  // verified class header (tools/adopt.py)

extern "C" HRESULT WINAPI D3DXCreateVolumeTextureFromFileInMemoryEx(
    IDirect3DDevice9* dev, LPCVOID data, UINT dataSize, UINT w, UINT h, UINT d, UINT mips,
    DWORD usage, D3DFORMAT fmt, D3DPOOL pool, DWORD filter, DWORD mipFilter, DWORD colorKey,
    void* srcInfo, PALETTEENTRY* palette, IDirect3DVolumeTexture9** texture);

namespace D3DDriver {

}

// FUNCTION: 0x008690F0
Graphics::TextureVolume* D3DDriver::D3DGraphicsDriver::CreateVolumeTextureFromMemory(unsigned int width, unsigned int height, unsigned int depth, unsigned int mips, unsigned int flags, int formatIndex, const void* data, unsigned int dataSize)
{
    IDirect3DVolumeTexture9* tex;
    unsigned upper = ((flags & 1) ? D3DUSAGE_DYNAMIC : 0) | ((flags & 4) ? D3DUSAGE_AUTOGENMIPMAP : 0);
    upper |= ((flags & 2) ? D3DUSAGE_WRITEONLY : 0);
    D3DFORMAT d3dFmt = s_formatToD3D[formatIndex];
    unsigned target = ((flags & 8) ? D3DUSAGE_RENDERTARGET : 0);
    unsigned usage = target | upper;
    D3DXCreateVolumeTextureFromFileInMemoryEx(device, data, dataSize, width, height, depth, mips,
        flags, d3dFmt, D3DPOOL_MANAGED, 0xffffffff, 0xffffffff, usage,
        0, 0, &tex);
    unsigned elemSize = s_formatElementSize[formatIndex];
    int fmt = formatIndex;
    D3DTextureVolume* obj = new D3DTextureVolume(tex, width, height, depth, mips, d3dFmt, elemSize, reinterpret_cast<D3DDriver::D3DGraphicsDriver*>(this));
    obj->SetFormat(fmt);
    return obj;
}
