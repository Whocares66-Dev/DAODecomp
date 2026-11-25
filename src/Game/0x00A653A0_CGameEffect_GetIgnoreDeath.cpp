// Candidate for 0x00A653A0 CGameEffect::GetIgnoreDeath. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CGameEffect.h"

// FUNCTION: 0x00A653A0
int CGameEffect::GetIgnoreDeath()
{
    int r = GetEffectsTableInt(0xb2b84870, 0);
    return r;
}
