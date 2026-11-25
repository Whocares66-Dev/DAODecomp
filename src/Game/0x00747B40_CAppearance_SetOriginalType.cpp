// Candidate for 0x00747B40 CAppearance::SetOriginalType. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CAppearance.h"


// FUNCTION: 0x00747B40
void CAppearance::SetOriginalType(unsigned short type)
{
    originalAppearanceType = type;
}
