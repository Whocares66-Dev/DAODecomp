// Candidate for 0x00620980 GUI::GUICommunityFeatures::IsAchievementShot. Check: python tools/daocheck.py <this file>

namespace GUI {
class GUICommunityFeatures {
public:
    static bool IsAchievementShot(void* info);
};
}

// FUNCTION: 0x00620980
bool __cdecl GUI::GUICommunityFeatures::IsAchievementShot(void* info)
{
    return *(int*)((char*)info + 0x1e8) == 1;
}
