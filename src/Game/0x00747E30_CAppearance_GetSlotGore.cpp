// Candidate for 0x00747E30 CAppearance::GetSlotGore.

#include "CAppearance.h"


// FUNCTION: 0x00747E30
float CAppearance::GetSlotGore(unsigned char slot)
{
    if (slot < 7) {
        return gore[slot];
    }
    return 0.0f;
}
