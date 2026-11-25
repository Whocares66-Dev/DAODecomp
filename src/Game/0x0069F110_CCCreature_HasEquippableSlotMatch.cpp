// Candidate for 0x0069F110 CCCreature::HasEquippableSlotMatch.

#include "CCCreature.h"
#include "CItem.h"  // verified class header (tools/adopt.py)



// FUNCTION: 0x0069F110
bool CCCreature::HasEquippableSlotMatch(void* item)
{
    return (((CItem*)((char*)item + 0x440))->GetEquippableSlots() & equippableSlotMask) != 0;
}
