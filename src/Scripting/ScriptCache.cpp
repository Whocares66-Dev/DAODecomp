#include "../../include/ScriptCache.h"
#define DAO_ADOPT_AREA_LOAD_TYPES
#include "Resources.h"
#undef DAO_ADOPT_AREA_LOAD_TYPES

namespace ECBase {
namespace ECString {
void __cdecl Format(void* dest, unsigned short* format, ...);
}
}
extern unsigned int DAT_00AF0468;

// FUNCTION: 0x00A2EFD0
ScriptCache::ScriptCache(std::wstring* path) : preloaded(0), extension() { extension = *path; }

// FUNCTION: 0x00A2F040
void ScriptCache::Preload(std::wstring* name)
{
    std::wstring tmp;
    wchar_t* ext = extension.chars();
    wchar_t* nm = name->chars();
    ECBase::ECString::Format(&tmp, (unsigned short*)L"%ls%ls", nm, ext);
    Resources res = Resources::FindNoWait(&tmp, DAT_00AF0468);
    if (res.resource != 0)
    {
        FUN_005ABD70(&res);
    }
}

// FUNCTION: 0x00A2F1F0
ScriptCache::~ScriptCache() {
    preloaded.Clear();
}
