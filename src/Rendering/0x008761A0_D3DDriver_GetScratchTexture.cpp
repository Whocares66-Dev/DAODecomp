#include <d3d9.h>

void __cdecl _invalid_parameter_noinfo();
extern int DAT_00c3a1a4;

namespace std {
template<class K, class V> struct map {
    void* find(void* a, void* b);
    V* operator[](const K* key);
};
}

class D3DDriver {
public:
    struct ScratchTextureKey {
        int width;
        int height;
        int format;
    };

    static std::map<ScratchTextureKey, IDirect3DTexture9*> g_scratchTextureCache;
    static IDirect3DTexture9* GetScratchTexture(int width, int height, int format, IDirect3DDevice9* device);
};

// FUNCTION: 0x008761A0
IDirect3DTexture9* D3DDriver::GetScratchTexture(int width, int height, int format, IDirect3DDevice9* device)
{
    struct { void* a; void* b; } pair;
    ScratchTextureKey key;
    struct { volatile int pad; int value; } sent;
    key.width = width;
    key.height = height;
    key.format = format;
    sent.value = DAT_00c3a1a4;

    void** node = (void**)g_scratchTextureCache.find(&pair, &key);
    if (node[0] == 0 || node[0] != (void*)&g_scratchTextureCache) {
        _invalid_parameter_noinfo();
    }
    if (node[1] != (void*)sent.value) {
        IDirect3DTexture9** slot = g_scratchTextureCache[&key];
        return *slot;
    }
    IDirect3DTexture9* tex;
    device->CreateTexture(width, height, 1, 0, (D3DFORMAT)format, D3DPOOL_SYSTEMMEM, &tex, 0);
    IDirect3DTexture9** slot = g_scratchTextureCache[&key];
    *slot = tex;
    return tex;
}
