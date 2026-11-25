// Candidate for 0x00747E10 CAppearance::SetSlotTintOverride. Check: python tools/daocheck.py <this file>

#include "CAppearance.h"


// FUNCTION: 0x00747E10
void CAppearance::SetSlotTintOverride(unsigned char slot, int value)
{
    if (slot < 7) {
        slotTintOverride[slot] = value;
    }
}
