// Candidate for 0x0073D080 CCObject::QueueJumpToLocation.

#include "CDataArrays.h"
#include "CCObject.h"

// FUNCTION: 0x0073D080
int CCObject::QueueJumpToLocation(void* position, int area, int flag, int a4, int a5)
{
    CDataArrays* p = new CDataArrays();
    p->SetVector(0, (Math::Vector4f*)position);
    p->SetVector(1, &orientation);
    p->SetFlag(0, flag);
    p->SetObject(0, area);
    QueueNewCommand(10, (int)p, a4, a5, 0, -1, 1);
    return 1;
}
