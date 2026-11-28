#include "GuiAbilityRecords.h"
#include "Ability.h"

// FUNCTION: 0x0062CD20
unsigned int GuiAbilityRecords::FindPrereqRoot(unsigned int abilityId, int maxSteps)
{
    Ability *ability = Find(abilityId);
    if (ability == 0)
        return abilityId;

    int steps = maxSteps;
    while (ability != 0)
    {
        if (steps == 0)
            break;
        if (ability->m168.Get() == 0)
            break;
        --steps;
        abilityId = ability->m168.Get();
        ability = Find(abilityId);
    }
    return abilityId;
}
