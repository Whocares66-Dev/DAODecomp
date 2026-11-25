class CreatureAbilities {
public:
    void* FindInstance(int abilityId, void* itemTag);
};

#include "CCCreatureStats.h"


// FUNCTION: 0x00719A70
void* CCCreatureStats::GetAbilityGuiInfo(int ability, int flag) {
    if (creatureAbilities != 0) {
        return creatureAbilities->FindInstance(ability, (void*)flag);
    }
    return 0;
}
