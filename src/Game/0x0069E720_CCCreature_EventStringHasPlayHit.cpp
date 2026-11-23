// FLAGS: /O2 /Ob0 /Oy /GS /EHsc /Gy /GF /MT /GR
// Candidate for 0x0069E720 CCCreature::EventStringHasPlayHit.
#include "ECBase/ECString.h"

class CCCreature {
public:
    bool EventStringHasPlayHit(void* event);
};

struct EventText {
    ECBase::ECString value;
    ~EventText();
};

#pragma strict_gs_check(on)
// FUNCTION: 0x0069E720
bool CCCreature::EventStringHasPlayHit(void* event)
{
    EventText text = {*(const wchar_t**)((char*)event + 0x1c)};
    return static_cast<ECBase::ECString&>(text.value).Find(L"|PlayHit", 0) >= 0;
}


