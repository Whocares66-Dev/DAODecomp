class CreatureAbilities {
public:
    void RemoveInstancesFromStats(unsigned int abilityType, void* creature);
};

class CCCreatureStats {
public:
    int pad0[0x5c / 4];
    void* creature;
    int pad1[(0x1b4 - 0x60) / 4];
    CreatureAbilities* creatureAbilities;
    void GuiAbilitiesRemoveIfOwner(int arg, void* creature);
};

// FUNCTION: 0x00719B50
void CCCreatureStats::GuiAbilitiesRemoveIfOwner(int arg, void* creature) {
    if (this->creature == creature) {
        CreatureAbilities* abilities = creatureAbilities;
        if (abilities != 0) {
            abilities->RemoveInstancesFromStats(arg, creature);
        }
    }
}
