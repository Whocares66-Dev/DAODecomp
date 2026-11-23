// Candidate for 0x0069E690 CCCreature::SwingIsMainHand.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

// Retain stack protection for the original string local.
struct SwingEventText : ECBase::ECString {
    wchar_t protection[0];
    __forceinline SwingEventText(const wchar_t* text) : ECBase::ECString(text) {}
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
