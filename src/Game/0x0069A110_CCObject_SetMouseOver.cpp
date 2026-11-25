// Candidate for 0x0069A110 CCObject::SetMouseOver. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCObject.h"

// FUNCTION: 0x0069A110
void CCObject::SetMouseOver(bool value)
{
    unk42F = value;
    UpdateGlow();
}
