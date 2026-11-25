// Candidate for 0x00A2A200 CResRef::IsNotEqual. Check: python tools/daocheck.py <this file>
#include "CResRef.h"
// Put the declarations it needs above (classes, callees, globals), then the function.


// FUNCTION: 0x00A2A200
bool CResRef::IsNotEqual(void* other) {
    return !Equals(other);
}
