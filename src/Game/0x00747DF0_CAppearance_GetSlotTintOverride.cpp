// Candidate for 0x00747DF0 CAppearance::GetSlotTintOverride.

#include "CAppearance.h"


// FUNCTION: 0x00747DF0
int CAppearance::GetSlotTintOverride(unsigned char slot)
{
    if (slot < 7) {
        return slotTintOverride[slot];
    }
    return 0;
}
