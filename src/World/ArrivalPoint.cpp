#include "ArrivalPoint.h"
#include "CResRef.h"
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
// FUNCTION: 0x006C52B0
ArrivalPoint &ArrivalPoint::operator=(const ArrivalPoint &src)
{
    reinterpret_cast<CResRef *>(&areaResRef)->CopyLowered(*(const CResRef *)&src.areaResRef);
    areaTag = src.areaTag;
    waypointTag = src.waypointTag;
    flags7C = src.flags7C;
    position = src.position;
    facing = src.facing;
    return *this;
}
// FUNCTION: 0x006C53A0
ArrivalPoint::ArrivalPoint(const ArrivalPoint &src)
    : areaResRef(src.areaResRef), areaTag(src.areaTag), waypointTag(src.waypointTag)
{
    flags7C = src.flags7C;
    position.x = src.position.x;
    position.y = src.position.y;
    position.z = src.position.z;
    facing.x = src.facing.x;
    facing.y = src.facing.y;
    facing.z = src.facing.z;
}
