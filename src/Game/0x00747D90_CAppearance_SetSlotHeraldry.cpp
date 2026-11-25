// Candidate for 0x00747D90 CAppearance::SetSlotHeraldry.

#include "CAppearance.h"


// FUNCTION: 0x00747D90
void CAppearance::SetSlotHeraldry(unsigned char slot, unsigned char value)
{
    if (slot < 7) {
        slotHeraldry[slot] = value;
    }
}
