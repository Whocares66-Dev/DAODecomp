#include "CCSoundObject.h"
// Candidate for 0x007C2060 CCSoundObject::SetAddToAreaFlag. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.


// FUNCTION: 0x007C2060
void CCSoundObject::SetAddToAreaFlag(bool flag)
{
    field_0x4a4 = flag;
}
