#pragma once
#include "Math/Vector4f.h"
#include "Pathfinding/Vector4f.h"

#pragma push_macro("std")
#undef std
#pragma push_macro("wstring")
#undef wstring
#pragma push_macro("ResRef")
#undef ResRef
#include "ResRef.h"
// CSAreaList callers may still use this spelling after ResRef.h was included.
typedef ResRef AreaListResRef;
#include <xmmintrin.h>
#include "ECBase/ECString.h"
// Loading records embed the 0xa0-byte arrival point at +0x30.
#pragma pack(push, 4)
class ArrivalPoint
{
  public:
    ResRef areaResRef;
    ECBase::ECString areaTag; // assigned through ECString::operator= 0x004C2AB0
    ECBase::ECString waypointTag;
    int flags7C;
    Pathfinding::Vector4f position; // assigned with a bare movaps (operator= 0x006C52B0)
    Pathfinding::Vector4f facing;
    ~ArrivalPoint();
    ArrivalPoint();
    ArrivalPoint &operator=(const ArrivalPoint &src);
    ArrivalPoint(const ArrivalPoint &src);
};
#pragma pack(pop)
#pragma pop_macro("ResRef")
#pragma pop_macro("wstring")
#pragma pop_macro("std")
