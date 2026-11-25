// Candidate for 0x00747D70 CAppearance::GetSlotHeraldry.

#include "CAppearance.h"


// FUNCTION: 0x00747D70
unsigned char CAppearance::GetSlotHeraldry(unsigned char slot)
{
    if (slot < 7) {
        return slotHeraldry[slot];
    }
    return 0xff;
}
