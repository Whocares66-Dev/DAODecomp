// Candidate for 0x006A2580 CCCreature::IsInCombat.

class CCCombatData {
public:
    int combatState;
};

class CCCreature {
public:
    int pad0[0xC60 / 4];
    CCCombatData* combatData;   // 0xC60
    bool IsInCombat();
};

// FUNCTION: 0x006A2580
bool CCCreature::IsInCombat()
{
    return combatData->combatState == 1;
}
