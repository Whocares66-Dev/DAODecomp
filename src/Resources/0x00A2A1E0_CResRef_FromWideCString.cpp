// Candidate for 0x00A2A1E0 CResRef::FromWideCString. Check: python tools/daocheck.py <this file>
#include "CResRef.h"


// FUNCTION: 0x00A2A1E0
CResRef* CResRef::FromWideCString(unsigned short* name) {
    SetFromWideCString((const wchar_t*)name);
    return this;
}
