#include <string>
#include <vector>
#include "CreatureProperty.h"
#include "CreatureProperties.h"

// FUNCTION: 0x00796170
void CreatureProperties::CloneDefaultProperties()
{
    ReserveIfAboveSize(s_defaultProperties.size());
    for (unsigned int i = 0; i < s_defaultProperties.size(); ++i) {
        push_back((CreatureProperty*)(*s_defaultProperties.GetOrDefault(i))->Clone(this));
    }
}
