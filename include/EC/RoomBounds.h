#pragma once

#include "ECBase/ECString.h"
#include "Math/Vector4f.h"

namespace EC
{
class RoomBounds
{
  public:
    RoomBounds() : minX(0.0f), minY(0.0f), minZ(0.0f), maxX(0.0f), maxY(0.0f), maxZ(0.0f), name(L"")
    {
    }
    RoomBounds(const float *min, const float *max, const wchar_t *n);
    RoomBounds(const Math::Vector4f &min, const Math::Vector4f &max, const wchar_t *n)
        : minX(min.x), minY(min.y), minZ(min.z), maxX(max.x), maxY(max.y), maxZ(max.z), name(n)
    {
    }
    float minX; // +0x0
    float minY; // +0x4
    float minZ; // +0x8
    float maxX; // +0xC
    float maxY; // +0x10
    float maxZ; // +0x14
    // +0x18: the engine string: built by ECString(const wchar_t*) 0x004C2480
    // (RoomBounds() 0x005C8CFE, RoomBounds(min, max, name) 0x005CFCE4), assigned
    // by ECString::operator= 0x004C2AB0 (RoomBoundsMap 0x005C9B51), copied by the
    // pool string's copy constructor 0x004C2510 (GetRoomBoundsMax 0x005D0DB4)
    ECBase::ECString name;
};
} // namespace EC
