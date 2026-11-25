// Candidate for 0x00747D30 CAppearance::GetSlotVariation.

#include "CAppearance.h"


// FUNCTION: 0x00747D30
unsigned char CAppearance::GetSlotVariation(unsigned char slot)
{
    if (slot < 7) {
        return slotVariation[slot];
    }
    return 0xff;
}
