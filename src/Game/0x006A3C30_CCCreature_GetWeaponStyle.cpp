// Candidate for 0x006A3C30 CCCreature::GetWeaponStyle.

class CCCombatData {
public:
    int pad0[0x5C / 4];
    int weaponStyle;   // 0x5C
};

class CCCreature {
public:
    int pad0[0xC60 / 4];
    CCCombatData* combatData;   // 0xC60
    int GetWeaponStyle();
};

// FUNCTION: 0x006A3C30
int CCCreature::GetWeaponStyle()
{
    CCCombatData* pCVar1 = combatData;
    if (pCVar1 != 0) {
        return pCVar1->weaponStyle;
    }
    return 0;
}
