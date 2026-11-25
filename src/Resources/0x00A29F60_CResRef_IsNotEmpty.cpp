// Candidate for 0x00A29F60 CResRef::IsNotEmpty. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "CResRef.h"

// FUNCTION: 0x00A29F60
bool CResRef::IsNotEmpty() const
{
    return data[33] != 0;
}
