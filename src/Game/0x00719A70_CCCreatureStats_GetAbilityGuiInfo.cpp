class CreatureAbilities {
public:
    void* FindInstance(int abilityId, void* itemTag);
};

class CCCreatureStats {
public:
    char pad0[0x1b4];
    CreatureAbilities* creatureAbilities;
    void* GetAbilityGuiInfo(int ability, int flag);
};

// FUNCTION: 0x00719A70
void* CCCreatureStats::GetAbilityGuiInfo(int ability, int flag) {
    if (creatureAbilities != 0) {
        return creatureAbilities->FindInstance(ability, (void*)flag);
    }
    return 0;
}
