#include "PCH/WorldPCH.h"
#include "ArrivalPoint.h"
#include "CResRef.h"
// Still a forced emission: CCModule.cpp keeps an inline copy of this destructor, so the original header
// had it inline and this object emitted the out-of-line copy from a user not identified yet.
// FUNCTION: 0x005FE060
inline __declspec(noinline) ArrivalPoint::~ArrivalPoint()
{
}

void dao_emit_ArrivalPoint_dtor(ArrivalPoint *p)
{
    p->~ArrivalPoint();
}

// FUNCTION: 0x005FE0C0
ArrivalPoint::ArrivalPoint()
{
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    facing.x = 0.0f;
    facing.y = 0.0f;
    facing.z = 0.0f;
}
