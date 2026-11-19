// Candidate for 0x006209A0 GUI::GUICommunityFeatures::IsPlayerShot. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GUI {
class GUICommunityFeatures {
public:
    static bool IsPlayerShot(void* info);
};
}

// FUNCTION: 0x006209A0
bool __cdecl GUI::GUICommunityFeatures::IsPlayerShot(void* info)
{
    return *(int*)((char*)info + 0x1e8) == 0;
}
