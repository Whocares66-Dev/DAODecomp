// Candidate for 0x00A2A200 CResRef::IsNotEqual. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CResRef.h"

// FUNCTION: 0x00A2A200
bool CResRef::IsNotEqual(void* other)
{
    return !Equals(other);
}
