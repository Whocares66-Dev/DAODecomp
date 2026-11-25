class CreatureAbilities {
public:
    void AddInstancesToStats(unsigned int abilityType, void* creature);
};

#include "CCCreatureStats.h"


// FUNCTION: 0x00719B30
void CCCreatureStats::GuiAbilitiesAddIfNotOwner(unsigned int arg, void* creature) {
    if (this->creature != creature) {
        CreatureAbilities* abilities = this->creatureAbilities;
        if (abilities != 0) {
            abilities->AddInstancesToStats(arg, creature);
        }
    }
}
