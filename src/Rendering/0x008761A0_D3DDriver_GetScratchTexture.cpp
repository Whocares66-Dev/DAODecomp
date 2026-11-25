#include <map>
#include <d3d9.h>
#include "D3DDriver/ScratchTextureKey.h"  // verified class header (tools/adopt.py)

namespace D3DDriver {
typedef std::map<ScratchTextureKey, IDirect3DTexture9*> ScratchTextureMap;
extern ScratchTextureMap g_scratchTextureCache;  // 0x00C3A1A0
IDirect3DTexture9* GetScratchTexture(int width, int height, int format, IDirect3DDevice9* device);
}

// Out of line in the exe: find 0x00875690, operator[] 0x00876050.
template<> D3DDriver::ScratchTextureMap::iterator D3DDriver::ScratchTextureMap::_Mybase::find(const D3DDriver::ScratchTextureKey& key);
template<> IDirect3DTexture9*& D3DDriver::ScratchTextureMap::operator[](const D3DDriver::ScratchTextureKey& key);

// FUNCTION: 0x008761A0
IDirect3DTexture9* D3DDriver::GetScratchTexture(int width, int height, int format, IDirect3DDevice9* device)
{
    ScratchTextureKey key;
    key.width = width;
    key.height = height;
    key.format = format;
    if (g_scratchTextureCache.find(key) != g_scratchTextureCache.end()) {
        return g_scratchTextureCache[key];
    }
    IDirect3DTexture9* tex;
    device->CreateTexture(width, height, 1, 0, (D3DFORMAT)format, D3DPOOL_SYSTEMMEM, &tex, 0);
    g_scratchTextureCache[key] = tex;
    return tex;
}
