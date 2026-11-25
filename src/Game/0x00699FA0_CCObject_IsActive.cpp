#include "CCObject.h"
// Candidate for 0x00699FA0 CCObject::IsActive. Check: python tools/daocheck.py <this file>

#pragma pack(1)
#pragma pack()

// FUNCTION: 0x00699FA0
int CCObject::IsActive()
{
    if (active != 0 && deactivationPending == 0) {
        return 1;
    }
    return 0;
}
