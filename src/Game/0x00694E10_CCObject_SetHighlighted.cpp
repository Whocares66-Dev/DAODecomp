// Candidate for 0x00694E10 CCObject::SetHighlighted. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCObject.h"

// FUNCTION: 0x00694E10
void CCObject::SetHighlighted(bool value)
{
    highlighted = value;
}
