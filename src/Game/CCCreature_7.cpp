// FLAGS: /O2 /Ob0 /Oy /GS /EHsc /Gy /GF /MT /GR
#include "ECBase/ECString.h"
#include "CCCreature.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

struct EventText {
    ECBase::ECString value;
    ~EventText();
};

// From src/Game/0x0069E720_CCCreature_EventStringHasPlayHit.cpp
// FUNCTION: 0x0069E720
bool CCCreature::EventStringHasPlayHit(void* event)
{
    EventText text = {*(const wchar_t**)((char*)event + 0x1c)};
    return static_cast<ECBase::ECString&>(text.value).Find(L"|PlayHit", 0) >= 0;
}

// From src/Game/0x006AB040_CCCreature_OnAttackImpactReactionEvent.cpp
// FUNCTION: 0x006AB040
void CCCreature::OnAttackImpactReactionEvent(void* event)
{
    bool useMain = true;
    if (event != 0)
    {
        ECBase::ECString name(*(const wchar_t**)((char*)event + 0x1c));
        if (((ECBase::ECString*)&name)->Find(L"Left", 0) != -1)
            useMain = false;
    }
    void* handRecord;
    if (useMain)
        handRecord = GetMainHandAttackRecord();
    else
        handRecord = GetOffHandAttackRecord();
    PlayMissEvadeReaction(event, handRecord);
}
