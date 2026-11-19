class CreatureAbilities {
public:
    bool HasItemAbilitySource(int abilityId, void* itemTag, int itemId);
};

class CCCreatureStats {
public:
    char pad0[0x1b4];
    CreatureAbilities* creatureAbilities;
    bool HasAbility(unsigned int ability, int abilityType);
    bool HasAbilitySource(int ability, void* a2, int a3);
};

// FUNCTION: 0x0071C0A0
bool CCCreatureStats::HasAbilitySource(int ability, void* a2, int a3) {
    if (creatureAbilities != 0) {
        return creatureAbilities->HasItemAbilitySource(ability, a2, a3);
    }
    return HasAbility(ability, 0);
}
