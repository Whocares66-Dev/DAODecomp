#pragma optimize("", off)
#define __forceinline __declspec(noinline) inline
// Candidate for 0x0069E690 CCCreature::SwingIsMainHand.

#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw
#undef __forceinline
#pragma optimize("", on)

// Retain stack protection for the original string local.
struct SwingEventText : std::wstring {
    wchar_t protection[0];
    __forceinline SwingEventText(const wchar_t* text) : std::wstring(text) {}
    __forceinline ~SwingEventText() {}
};

class CCCreature {
public:
    bool SwingIsMainHand(void* event);
};

// FUNCTION: 0x0069E690
bool CCCreature::SwingIsMainHand(void* event)
{
    SwingEventText text(*(const wchar_t**)((char*)event + 0x1c));
    int found = ((ECBase::ECString*)&text)->Find(L"|Left", 0);
    return found == -1;
}
