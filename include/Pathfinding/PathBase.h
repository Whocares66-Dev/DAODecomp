#pragma once

#include <vector>
#include "Pathfinding/Vector4f.h"

namespace Pathfinding
{
class PathBase
{
  public:
    ~PathBase()
    {
    }
    PathBase();

    // Also inlined in MovementPath::Reset.
    inline void Reset()
    {
        tailLength = -1.0f;
        hasValidSearch = false;
        routeSearchDone = false;
        smoothedThroughIndex = 0;
        collapseEndIndex = 0;
        abstractRouteIndex = 0;
        legStartCell = 0;
        cornerPassCount = 0;
        cornersCutThroughIndex = 0;
        stepCount = 0;
        incompleteLegCount = 0;
        abstractRoute.resize(0);
        superRoute.resize(0);
    }

    bool hasValidSearch;                     // +0x0
    bool routeSearchDone;                    // +0x1
    char pad_0002[0x2];                      // +0x2 unproven
    std::vector<unsigned int> abstractRoute; // +0x4: packed (block << 16 | entrance) nodes
    std::vector<unsigned int> superRoute;    // +0x14
    int stepCount;                           // +0x24
    int legStartCell;                        // +0x28
    int abstractRouteIndex;                  // +0x2C
    int smoothedThroughIndex;                // +0x30
    int collapseEndIndex;                    // +0x34
    float tailLength;                        // +0x38
    int cornersCutThroughIndex;              // +0x3C
    int cornerPassCount;                     // +0x40
    int smoothingStartIndex;                 // +0x44
    int incompleteLegCount;                  // +0x48
    int unk4C;                               // +0x4C
    // +0x50, +0x60: Setup 0x00A4D8E0 copies each whole with movaps; the
    // constructor zeroes x, y and z only
    Pathfinding::Vector4f startPosition; // +0x50
    Pathfinding::Vector4f goalPosition;  // +0x60
};
} // namespace Pathfinding
