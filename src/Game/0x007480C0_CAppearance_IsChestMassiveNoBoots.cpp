// Candidate for 0x007480C0 CAppearance::IsChestMassiveNoBoots. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CAppearance.h"


// FUNCTION: 0x007480C0
bool CAppearance::IsChestMassiveNoBoots() const
{
    return slotBaseItem[0] == 0x16;
}
