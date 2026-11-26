// Candidate for 0x0062AF50 CreatureAbilities::DetachInstanceCooldown.

#include "Stub.h"
#include "CreatureAbilities.h"

class AbilityInstance {
public:
    void* FindInList(int abilityId, void* instanceList, void* itemTag);
    void SetCooldownEntry(void* cooldown_entry);
};



// FUNCTION: 0x0062AF50
void CreatureAbilities::DetachInstanceCooldown(int abilityId, int type, void* tag)
{
    AbilityInstance* ai = (AbilityInstance*)((AbilityInstance*)this)->FindInList(abilityId, ((Stub*)GetInstanceList(type))->GetAddress_0xC(), tag);
    if (ai != 0) {
        ai->SetCooldownEntry(0);
    }
}
