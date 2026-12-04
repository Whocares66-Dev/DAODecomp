#include "EC/RoomBounds.h"
#include <new>

// From src/World/0x005C8CE0_EC_RoomBounds_RoomBounds.cpp
// FUNCTION: 0x005C8CE0
inline __declspec(noinline) EC::RoomBounds::RoomBounds()
    : minX(0.0f), minY(0.0f), minZ(0.0f), maxX(0.0f), maxY(0.0f), maxZ(0.0f), name(L"")
{
}

EC::RoomBounds *dao_emit_RoomBounds_ctor(void *mem)
{
    return ::new (mem) EC::RoomBounds();
}

// From src/World/0x005CFCB0_EC_RoomBounds_RoomBounds.cpp
// FUNCTION: 0x005CFCB0
EC::RoomBounds::RoomBounds(const float *min, const float *max, const wchar_t *n)
    : minX(min[0]), minY(min[1]), minZ(min[2]), maxX(max[0]), maxY(max[1]), maxZ(max[2]), name(n)
{
}
