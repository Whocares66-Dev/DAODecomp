class CreatureAbilities {
public:
    bool HasItemAbilitySource(int abilityId, void* itemTag, int itemId);
};

#include "CCCreatureStats.h"


// FUNCTION: 0x0071C0A0
bool CCCreatureStats::HasAbilitySource(int ability, void* a2, int a3) {
    if (creatureAbilities != 0) {
        return creatureAbilities->HasItemAbilitySource(ability, a2, a3);
    }
    return HasAbility(ability, 0);
}
