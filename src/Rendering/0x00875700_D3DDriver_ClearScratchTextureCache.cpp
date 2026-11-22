// Candidate for 0x00875700 D3DDriver::ClearScratchTextureCache.
#include <d3d9.h>
#include <map>
#include "D3DDriver/ScratchTextureKey.h"  // verified class header (tools/adopt.py)

namespace D3DDriver {
    typedef std::map<ScratchTextureKey, IDirect3DTexture9*> ScratchMap;
    extern ScratchMap g_scratchTextureCache;
    void ClearScratchTextureCache();
}

template<class It>
struct ForEachState {
    It it;
    bool more;
};

// FUNCTION: 0x00875700
void __cdecl D3DDriver::ClearScratchTextureCache(void)
{
    static IDirect3DTexture9* s_defaultValue;
    ForEachState<ScratchMap::const_iterator> s;
    if (!g_scratchTextureCache.empty()) {
        s.it = g_scratchTextureCache.begin();
        s.more = true;
        for (;;) {
            IDirect3DTexture9* const& tex = s.more ? s.it->second : s_defaultValue;
            bool cur = s.more;
            tex->Release();
            if (!cur) break;
            ++s.it;
            if (s.it == g_scratchTextureCache.end() || !s.more) break;
        }
    }
    g_scratchTextureCache.clear();
}
