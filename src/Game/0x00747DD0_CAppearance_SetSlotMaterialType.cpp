// Candidate for 0x00747DD0 CAppearance::SetSlotMaterialType. Check: python tools/daocheck.py <this file>

#include "CAppearance.h"


// FUNCTION: 0x00747DD0
void CAppearance::SetSlotMaterialType(unsigned char slot, int value)
{
    if (slot < 7) {
        slotMaterialType[slot] = value;
    }
}
