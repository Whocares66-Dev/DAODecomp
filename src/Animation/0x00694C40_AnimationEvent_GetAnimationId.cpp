// Candidate for 0x00694C40 AnimationEvent::GetAnimationId.

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int storage[7];
};
}

class GdaTables {
public:
    static int __cdecl GetAnimId(std::wstring* name);
};

class AnimationEvent {
public:
    char pad0[0x18];
    const wchar_t* name18;
    int GetAnimationId();
};

// FUNCTION: 0x00694C40
int AnimationEvent::GetAnimationId()
{
    std::wstring s(this->name18);
    return GdaTables::GetAnimId(&s);
}
