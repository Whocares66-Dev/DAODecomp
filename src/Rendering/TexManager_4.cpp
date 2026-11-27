#include "ECBase/ECString.h"
#include <map>
#include <string>
#include <utility>

typedef std::map<std::wstring, std::wstring> WMap;

struct FindResult {
    WMap::iterator it;
    bool found;
};

struct WMapEx : WMap {
    FindResult* find_pair(FindResult* out, const std::wstring& key);
};

// From src/Rendering/0x00847BE0_TexManager_TexturePool_FindShapeList.cpp
// FUNCTION: 0x00847BE0
FindResult* WMapEx::find_pair(FindResult* out, const std::wstring& key)
{
    *(int*)&out->it = 0;
    ((int*)&out->it)[1] = 0;
    out->found = false;
    WMap::iterator i = find(key);
    if (i != end()) {
        out->found = true;
        out->it = i;
    }
    return out;
}
