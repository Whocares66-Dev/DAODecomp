#include "CreatureProperties.h"
#include <string>
#include <vector>
#include "CreatureProperty.h"

// From src/Game/0x00795BA0_CreatureProperties_RegenerateAll.cpp
// FUNCTION: 0x00795BA0
void CreatureProperties::RegenerateAll(int elapsed)
{
    for (unsigned int i = 0; i < s_defaultProperties.size(); ++i) {
        const ECBase::ECDynArray<CreatureProperty*>& self = *this;
        self[i]->Regenerate(elapsed);
    }
}

// From src/Game/0x00796170_CreatureProperties_CloneDefaultProperties.cpp
// FUNCTION: 0x00796170
void CreatureProperties::CloneDefaultProperties()
{
    ReserveIfAboveSize(s_defaultProperties.size());
    for (unsigned int i = 0; i < s_defaultProperties.size(); ++i) {
        push_back((CreatureProperty*)(*s_defaultProperties.GetOrDefault(i))->Clone(this));
    }
}
