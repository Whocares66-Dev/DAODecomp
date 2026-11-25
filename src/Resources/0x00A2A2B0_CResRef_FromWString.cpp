// Candidate for 0x00A2A2B0 CResRef::FromWString. Check: python tools/daocheck.py <this file>

#include "CResRef.h"

// FUNCTION: 0x00A2A2B0
void* CResRef::FromWString(void* wstring) {
    int buf[17];
    SetFromWString((char*)buf + 3, wstring);
    return this;
}
