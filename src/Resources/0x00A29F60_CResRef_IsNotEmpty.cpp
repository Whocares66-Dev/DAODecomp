// Candidate for 0x00A29F60 CResRef::IsNotEmpty. Check: python tools/daocheck.py <this file>
#include "CResRef.h"
// Put the declarations it needs above (classes, callees, globals), then the function.


// FUNCTION: 0x00A29F60
bool CResRef::IsNotEmpty() const {
    return ((ResRef*)this)->name[0] != 0;
}
