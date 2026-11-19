// Candidate for 0x00AD8950 AnimationManager_FindTree_KeyString_atexit.

namespace std {
struct wstring {
    char pad0[0x1c];
    ~wstring();
};
}

namespace Animation {
namespace AnimationManager {
namespace FindTree {
extern std::wstring s_keyString;
}
}
}

// FUNCTION: 0x00AD8950
void AnimationManager_FindTree_KeyString_atexit(void)
{
    Animation::AnimationManager::FindTree::s_keyString.~wstring();
}
