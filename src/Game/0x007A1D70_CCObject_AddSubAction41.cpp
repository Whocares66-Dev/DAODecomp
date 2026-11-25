// Candidate for 0x007A1D70 CCObject::AddSubAction41.

#include "CCObject.h"


// FUNCTION: 0x007A1D70
int __stdcall CCObject::AddSubAction41(CCObject* owner, unsigned int targetId, float distance, int value, int front)
{
    if (owner != 0) {
        CDataArrays* p = new CDataArrays();
        p->SetObject(0, targetId);
        p->SetFloat(0, distance);
        p->SetInteger(0, value);
        owner->AddSubAction(0x29, (int)p, front, 0, 0);
        return 1;
    }
    return 0;
}
