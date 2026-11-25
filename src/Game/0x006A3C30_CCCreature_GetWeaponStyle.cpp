// Candidate for 0x006A3C30 CCCreature::GetWeaponStyle.

class CCCombatData {
public:
    int pad0[0x5C / 4];
    int weaponStyle;   // 0x5C
};

#include "CCCreature.h"


// FUNCTION: 0x006A3C30
int CCCreature::GetWeaponStyle()
{
    CCCombatData* pCVar1 = combatData;
    if (pCVar1 != 0) {
        return pCVar1->weaponStyle;
    }
    return 0;
}
