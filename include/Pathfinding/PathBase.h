#pragma once

#include <vector>

namespace Pathfinding
{
class PathBase
{
  public:
    ~PathBase();
    PathBase();
    bool hasValidSearch;               // +0x0
    bool routeSearchDone;              // +0x1
    char pad_0002[0x2];                // +0x2 unproven
    std::vector<void *> abstractRoute; // +0x4
    std::vector<void *> superRoute;    // +0x14
    int stepCount;                     // +0x24
    int legStartCell;                  // +0x28
    int abstractRouteIndex;            // +0x2C
    int smoothedThroughIndex;          // +0x30
    int collapseEndIndex;              // +0x34
    volatile float tailLength;         // +0x38
    int cornersCutThroughIndex;        // +0x3C
    int cornerPassCount;               // +0x40
    int smoothingStartIndex;           // +0x44
    int incompleteLegCount;            // +0x48
    int unk4C;                         // +0x4C
    float startX;                      // +0x50
    float startY;                      // +0x54
    float startZ;                      // +0x58
    int unk5C;                         // +0x5C
    float goalX;                       // +0x60
    float goalY;                       // +0x64
    float goalZ;                       // +0x68
};
} // namespace Pathfinding
