// Candidate for 0x007480B0 CAppearance::IsChestClothing. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CAppearance.h"


// FUNCTION: 0x007480B0
bool CAppearance::IsChestClothing() const
{
    return slotBaseItem[0] == 0x26;
}
