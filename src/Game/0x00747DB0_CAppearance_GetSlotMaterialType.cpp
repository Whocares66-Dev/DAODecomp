// Candidate for 0x00747DB0 CAppearance::GetSlotMaterialType.

#include "CAppearance.h"


// FUNCTION: 0x00747DB0
int CAppearance::GetSlotMaterialType(unsigned char slot)
{
    if (slot < 7) {
        return slotMaterialType[slot];
    }
    return 0xff;
}
