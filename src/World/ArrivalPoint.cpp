#include "ArrivalPoint.h"
#include "CResRef.h"
// Resource-reference helper called by the executable assignment operator.
#pragma pack(push, 1)
struct C2
{
    unsigned char a, b;
};
struct C4
{
    C2 a, b;
};
struct C8
{
    C4 a, b;
};
struct C16
{
    C8 a, b;
};
struct C64
{
    C16 a, b, c, d;
};
struct PS
{
    int a[17];
};
#pragma pack(pop)
// FUNCTION: 0x005FE060
ArrivalPoint::~ArrivalPoint()
{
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
    PS tmp;
    typedef void (CResRef::*CopyLoweredOutFn)(CResRef *, const CResRef *);
    const CopyLoweredOutFn copyLowered =
        reinterpret_cast<CopyLoweredOutFn>(static_cast<CResRef (CResRef::*)(const CResRef &)>(&CResRef::CopyLowered));
    (reinterpret_cast<CResRef *>(this)->*copyLowered)((CResRef *)((char *)&tmp + 7), (const CResRef *)&src);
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
