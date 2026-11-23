#include <string>
#include <vector>
#include "CreatureProperty.h"
#include "CreatureProperties.h"

// FUNCTION: 0x00795BA0
void CreatureProperties::RegenerateAll(int elapsed)
{
    for (unsigned int i = 0; i < s_defaultProperties.size(); ++i) {
        const ECBase::ECDynArray<CreatureProperty*>& self = *this;
        self[i]->Regenerate(elapsed);
    }
}
