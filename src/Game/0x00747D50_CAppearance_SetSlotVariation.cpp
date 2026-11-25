// Candidate for 0x00747D50 CAppearance::SetSlotVariation.

#include "CAppearance.h"


// FUNCTION: 0x00747D50
void CAppearance::SetSlotVariation(unsigned char slot, unsigned char variation)
{
    if (slot < 7) {
        slotVariation[slot] = variation;
    }
}
