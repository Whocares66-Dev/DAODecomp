#include "EC/RoomBounds.h"
#include <new>

#pragma inline_depth(0)
EC::RoomBounds *dao_emit_RoomBounds_ctor(void *mem)
{
    return ::new (mem) EC::RoomBounds();
}
#pragma inline_depth()

// From src/World/0x005CFCB0_EC_RoomBounds_RoomBounds.cpp
// FUNCTION: 0x005CFCB0
EC::RoomBounds::RoomBounds(const float *min, const float *max, const wchar_t *n)
    : minX(min[0]), minY(min[1]), minZ(min[2]), maxX(max[0]), maxY(max[1]), maxZ(max[2]), name(n)
{
}
