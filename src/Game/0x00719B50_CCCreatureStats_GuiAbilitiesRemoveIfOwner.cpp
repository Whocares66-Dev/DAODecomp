class CreatureAbilities {
public:
    void RemoveInstancesFromStats(unsigned int abilityType, void* creature);
};

#include "CCCreatureStats.h"


// FUNCTION: 0x00719B50
void CCCreatureStats::GuiAbilitiesRemoveIfOwner(int arg, void* creature) {
    if (this->creature == creature) {
        CreatureAbilities* abilities = creatureAbilities;
        if (abilities != 0) {
            abilities->RemoveInstancesFromStats(arg, creature);
        }
    }
}
