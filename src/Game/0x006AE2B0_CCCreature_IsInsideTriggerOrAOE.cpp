// Candidate for 0x006AE2B0 CCCreature::IsInsideTriggerOrAOE. Check: python tools/daocheck.py <this file>

#include "CCCreature.h"

// FUNCTION: 0x006AE2B0
bool CCCreature::IsInsideTriggerOrAOE(unsigned int id)
{
    return triggerSet.VectorContains(id);
}
