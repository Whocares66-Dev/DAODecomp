// Candidate for 0x00A2A2B0 CResRef::FromWString. Check: python tools/daocheck.py <this file>
#include "CResRef.h"


// FUNCTION: 0x00A2A2B0
CResRef::CResRef(const ECBase::ECString& name) throw() {
    SetFromWString(name);
}
