#include "Stub.h"
// Candidate for 0x00719F90 CCCreatureStats::GetStringAttr_0x7C

#include <LocString.h>



class CCCreatureStats {
public:
    char pad0[0x7c];
    Stub className;
    ECBase::ECString GetStringAttr_0x7C();
};

// FUNCTION: 0x00719F90
ECBase::ECString CCCreatureStats::GetStringAttr_0x7C() {
    return *((LocString*)((const ECBase::ECString*)className.GetAddress_0xC()))->GetText();
}
