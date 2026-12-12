#pragma once
#include "Pathfinding/Vector4f.h"

namespace Pathfinding
{
// One end of the route: a position, the facing there and the area (0x30 bytes, 16-aligned; the goal at +0x30,
// the start at +0x60). Clear 0x00A62F30 and Reset 0x00A62890 clear both ends through Clear().
struct PathEnd
{
    Pathfinding::Vector4f position;  // +0x00
    Pathfinding::Vector4f direction; // +0x10
    int areaId;                      // +0x20

    PathEnd() : position(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), areaId(-1)
    {
    }
    void Clear()
    {
        SetXYZ(position, 0.0f, 0.0f, 0.0f);
        SetXYZ(direction, 0.0f, 0.0f, 0.0f);
        areaId = -1;
    }
};
} // namespace Pathfinding
