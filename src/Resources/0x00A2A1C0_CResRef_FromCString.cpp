// Candidate for 0x00A2A1C0 CResRef::FromCString. Check: python tools/daocheck.py <this file>
#include "CResRef.h"


// FUNCTION: 0x00A2A1C0
void* CResRef::FromCString(char* name) {
    SetFromCString(name);
    return this;
}
