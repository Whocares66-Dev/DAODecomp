// Candidate for 0x006AE0A0 CCCreature::SetCombatState.

class CCCombatData {
public:
    int combatState;  // 0x00
};

class AttrBool {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void Set(bool value);  // slot 21 (+0x54)
    int unk_pad[3];  // sizeof(AttrBool) = 0x10
};

#include "CCCreature.h"


// FUNCTION: 0x006AE0A0
void CCCreature::SetCombatState(int state)
{
    CCCombatData* cd = combatData;
    if (cd->combatState != state)
    {
        cd->combatState = state;
        if (state == 1)
            EnterCombat();
        else
            LeaveCombat();
        UpdateAILevel();
        inCombatAttribute.Set(state == 1);
    }
}
