// Candidate for 0x006209B0 GUI::GUICommunityFeatures::IsStoryShot. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUICommunityFeatures {
public:
    static bool IsStoryShot(void* info);
};
}

// FUNCTION: 0x006209B0
bool __cdecl GUI::GUICommunityFeatures::IsStoryShot(void* info)
{
    return *(int*)((char*)info + 0x1e8) == 2;
}
