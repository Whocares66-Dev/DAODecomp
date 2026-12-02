#pragma once

#include "ECBase/ECString.h"
#include "Math/Vector4f.h"

namespace EC
{
class RoomBounds
{
  public:
    RoomBounds();
    RoomBounds(const float *min, const float *max, const wchar_t *n);
    RoomBounds(const Math::Vector4f &min, const Math::Vector4f &max, const wchar_t *n)
        : minX(min.x), minY(min.y), minZ(min.z), maxX(max.x), maxY(max.y), maxZ(max.z), name(n)
    {
    }
    float minX; // +0x0 own, 1 files; also: Vector3 mins (used, 1 files), ? minX
                // (used, 4 files), ? data (used, 1 files)
    float minY; // +0x4 own, 1 files; also: ? minY (used, 4 files), ? b (used, 1
                // files)
    float minZ; // +0x8 own, 1 files; also: float minX, minY, minZ (used, 1
                // files), ? minZ (used, 3 files), ? c (used, 1 files)
    float maxX; // +0xC own, 1 files; also: Vector3 maxs (used, 1 files), ? maxX
                // (used, 4 files), ? d (used, 1 files)
    float maxY; // +0x10 own, 1 files; also: ? maxY (used, 4 files), ? e (used, 1
                // files)
    float maxZ; // +0x14 own, 1 files; also: float minX, minY, minZ, maxX, maxY,
                // maxZ (used, 3 files), float maxX, maxY, maxZ (used, 1 files),
                // float a,b,c,d,e, f (used, 1 files)
    // +0x18: the engine string: built by ECString(const wchar_t*) 0x004C2480
    // (RoomBounds() 0x005C8CFE, RoomBounds(min, max, name) 0x005CFCE4), assigned
    // by ECString::operator= 0x004C2AB0 (RoomBoundsMap 0x005C9B51), copied by the
    // pool string's copy constructor 0x004C2510 (GetRoomBoundsMax 0x005D0DB4)
    ECBase::ECString name;
};
} // namespace EC
