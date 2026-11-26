#include "CreatureAbilities.h"
#include "AbilityInstance.h"
#include "SmartData/Attribute.h"

// From src/Game/0x00629F90_CreatureAbilities_GetInstanceList.cpp
// FUNCTION: 0x00629F90
void* CreatureAbilities::GetInstanceList(unsigned int abilityType)
{
    switch (abilityType) {
    case 3:
        return &this->skills;
    case 2:
        return &this->spells;
    case 4:
        return &this->itemAbilities;
    case 1:
        return &this->talents;
    default:
        return &this->talents;
    }
}

// From src/Game/0x0062AFD0_CreatureAbilities_SetInstanceError.cpp
// FUNCTION: 0x0062AFD0
void CreatureAbilities::SetInstanceError(int abilityId, int errorStrRef, void* itemTag)
{
    AbilityInstance* inst = (AbilityInstance*)FindInstance(abilityId, itemTag);
    if (inst != 0) {
        inst->isError.Set(errorStrRef != -1);
        inst->error.Set(errorStrRef);
    }
}
