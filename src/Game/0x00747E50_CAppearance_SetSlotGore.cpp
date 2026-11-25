// Candidate for 0x00747E50 CAppearance::SetSlotGore. Check: python tools/daocheck.py <this file>

#include "CAppearance.h"


// FUNCTION: 0x00747E50
void CAppearance::SetSlotGore(unsigned char slot, float value)
{
    if (slot < 7) {
        gore[slot] = value;
    }
}
