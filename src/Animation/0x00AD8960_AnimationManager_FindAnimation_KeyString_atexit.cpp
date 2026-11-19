// Candidate for 0x00AD8960 AnimationManager_FindAnimation_KeyString_atexit.

namespace std {
struct wstring {
    ~wstring();
};
}

namespace Animation {
struct AnimationManager {
    struct FindAnimation {
        static std::wstring s_keyString;
    };
};
}

// FUNCTION: 0x00AD8960
void AnimationManager_FindAnimation_KeyString_atexit(void)
{
    Animation::AnimationManager::FindAnimation::s_keyString.~wstring();
}
