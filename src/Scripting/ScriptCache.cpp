#include "../../include/ScriptCache.h"
#define DAO_ADOPT_AREA_LOAD_TYPES
#include "Resources.h"
#undef DAO_ADOPT_AREA_LOAD_TYPES

// The exe keeps push_back out of line for this instantiation (0x005ABD70).
namespace std { template<> void vector<Resources, allocator<Resources> >::push_back(const Resources& value); }
extern unsigned int DAT_00AF0468;

// FUNCTION: 0x00A2EFD0
ScriptCache::ScriptCache(ECBase::ECString* path) : preloaded(0), extension() { extension = *path; }

// FUNCTION: 0x00A2F040
void ScriptCache::Preload(ECBase::ECString* name)
{
    ECBase::ECString tmp;
    const wchar_t* ext = extension.c_str();
    const wchar_t* nm = name->c_str();
    ECBase::ECString::Format(&tmp, L"%ls%ls", nm, ext);
    Resources res = Resources::FindNoWait(&tmp, DAT_00AF0468);
    if (res.resource != 0)
    {
        preloaded.push_back(res);

    }
}

// FUNCTION: 0x00A2F1F0
ScriptCache::~ScriptCache() {
    preloaded.Clear();
}
