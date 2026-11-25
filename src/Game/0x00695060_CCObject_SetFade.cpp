// Candidate for 0x00695060 CCObject::SetFade. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CCObject.h"

// FUNCTION: 0x00695060
void CCObject::SetFade(float alpha, bool flag)
{
    fadeValue = alpha;
    fadeFlag = flag;
}
