// Candidate for 0x0069F110 CCCreature::HasEquippableSlotMatch.

#include "CItem.h"  // verified class header (tools/adopt.py)


class CCCreature {
public:
    int pad0[0xCB0 / 4];
    unsigned int equippableSlotMask;  // 0xCB0
    bool HasEquippableSlotMatch(void* item);
};

// FUNCTION: 0x0069F110
bool CCCreature::HasEquippableSlotMatch(void* item)
{
    return (((CItem*)((char*)item + 0x440))->GetEquippableSlots() & equippableSlotMask) != 0;
}
