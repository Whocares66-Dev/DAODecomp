#include "../../include/EC/RoomBoundsMap.h"

// FUNCTION: 0x005C9AA0
EC::RoomBoundsMap::RoomBoundsMap(float a0, float a1, float a2, float a3, float a4, float a5, std::wstring s)
{
    bounds.minX = a0;
    bounds.minY = a1;
    bounds.minZ = a2;
    bounds.maxX = a3;
    bounds.maxY = a4;
    bounds.maxZ = a5;
    bounds.label = s;
}

// FUNCTION: 0x005C9B80 EC::RoomBoundsMap::~RoomBoundsMap
EC::RoomBoundsMap::~RoomBoundsMap()
{
}
