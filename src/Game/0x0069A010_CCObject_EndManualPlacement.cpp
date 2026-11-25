// Candidate for 0x0069A010 CCObject::EndManualPlacement. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCObject.h"

// FUNCTION: 0x0069A010
void CCObject::EndManualPlacement()
{
    this->manualPlacement = 0;
}
