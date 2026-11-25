// Candidate for 0x00699FE0 CCObject::ForScript_Engine_SetImmortal. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCObject.h"

// FUNCTION: 0x00699FE0
void CCObject::ForScript_Engine_SetImmortal(int param_1)
{
    immortal = param_1;
}
