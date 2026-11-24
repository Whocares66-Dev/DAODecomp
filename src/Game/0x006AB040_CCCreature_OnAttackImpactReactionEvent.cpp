// FLAGS: /O2 /Ob0 /Oy /GS /EHsc /Gy /GF /MT /GR
// Candidate for 0x006AB040 CCCreature::OnAttackImpactReactionEvent.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
class CCCreature {
public:
    void* GetMainHandAttackRecord();
    void* GetOffHandAttackRecord();
    bool PlayMissEvadeReaction(void* event, void* handRecord);
    void OnAttackImpactReactionEvent(void* event);
};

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




