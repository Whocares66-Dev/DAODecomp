#include "../../include/AnimationEvent.h"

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

// From src/Animation/0x00694C40_AnimationEvent_GetAnimationId.cpp
// FUNCTION: 0x00694C40
int AnimationEvent::GetAnimationId()
{
    std::wstring s(this->name18);
    return GdaTables::GetAnimId(&s);
}
