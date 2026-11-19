class CreatureAbilities {
public:
    void AddInstancesToStats(unsigned int abilityType, void* creature);
};

class CCCreatureStats {
public:
    char pad0[0x5c];
    void* creature;
    char pad1[0x1b4 - 0x60];
    CreatureAbilities* creatureAbilities;
    void GuiAbilitiesAddIfNotOwner(unsigned int arg, void* creature);
};

// FUNCTION: 0x00719B30
void CCCreatureStats::GuiAbilitiesAddIfNotOwner(unsigned int arg, void* creature) {
    if (this->creature != creature) {
        CreatureAbilities* abilities = this->creatureAbilities;
        if (abilities != 0) {
            abilities->AddInstancesToStats(arg, creature);
        }
    }
}
