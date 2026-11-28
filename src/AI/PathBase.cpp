#include "Pathfinding/PathBase.h"

namespace ECMemory
{
}

namespace Pathfinding
{
struct PathVec
{
    void *first;
    void *last;
    void *end;
    __forceinline void Tidy()
    {
        if (first != 0)
        {
            ::operator delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
};
} // namespace Pathfinding

extern float DAT_00AE2E00;

#include <stddef.h>
namespace
{
typedef Pathfinding::PathBase StdLayoutClass0;
typedef char StdOffset0_hasValidSearch[offsetof(StdLayoutClass0, hasValidSearch) == 0x0 ? 1 : -1];
typedef char StdOffset0_routeSearchDone[offsetof(StdLayoutClass0, routeSearchDone) == 0x1 ? 1 : -1];
typedef char StdOffset0_pad_0002[offsetof(StdLayoutClass0, pad_0002) == 0x2 ? 1 : -1];
typedef char StdOffset0_abstractRoute[offsetof(StdLayoutClass0, abstractRoute) == 0x4 ? 1 : -1];
typedef char StdOffset0_superRoute[offsetof(StdLayoutClass0, superRoute) == 0x14 ? 1 : -1];
typedef char StdOffset0_stepCount[offsetof(StdLayoutClass0, stepCount) == 0x24 ? 1 : -1];
typedef char StdOffset0_legStartCell[offsetof(StdLayoutClass0, legStartCell) == 0x28 ? 1 : -1];
typedef char StdOffset0_abstractRouteIndex[offsetof(StdLayoutClass0, abstractRouteIndex) == 0x2C ? 1 : -1];
typedef char StdOffset0_smoothedThroughIndex[offsetof(StdLayoutClass0, smoothedThroughIndex) == 0x30 ? 1 : -1];
typedef char StdOffset0_collapseEndIndex[offsetof(StdLayoutClass0, collapseEndIndex) == 0x34 ? 1 : -1];
typedef char StdOffset0_tailLength[offsetof(StdLayoutClass0, tailLength) == 0x38 ? 1 : -1];
typedef char StdOffset0_cornersCutThroughIndex[offsetof(StdLayoutClass0, cornersCutThroughIndex) == 0x3C ? 1 : -1];
typedef char StdOffset0_cornerPassCount[offsetof(StdLayoutClass0, cornerPassCount) == 0x40 ? 1 : -1];
typedef char StdOffset0_smoothingStartIndex[offsetof(StdLayoutClass0, smoothingStartIndex) == 0x44 ? 1 : -1];
typedef char StdOffset0_incompleteLegCount[offsetof(StdLayoutClass0, incompleteLegCount) == 0x48 ? 1 : -1];
typedef char StdOffset0_unk4C[offsetof(StdLayoutClass0, unk4C) == 0x4C ? 1 : -1];
typedef char StdOffset0_startPosition[offsetof(StdLayoutClass0, startPosition) == 0x50 ? 1 : -1];
typedef char StdOffset0_goalPosition[offsetof(StdLayoutClass0, goalPosition) == 0x60 ? 1 : -1];
} // namespace

// From src/AI/0x00A477B0_Pathfinding_PathBase_PathBase.cpp
// FUNCTION: 0x00A477B0
Pathfinding::PathBase::~PathBase()
{
}

// From src/AI/0x00A48220_Pathfinding_PathBase_PathBase.cpp
// FUNCTION: 0x00A48220
Pathfinding::PathBase::PathBase()
{
    startPosition.x = 0.0f;
    startPosition.y = 0.0f;
    startPosition.z = 0.0f;
    goalPosition.x = 0.0f;
    goalPosition.y = 0.0f;
    goalPosition.z = 0.0f;
    double value = DAT_00AE2E00;
    hasValidSearch = false;
    tailLength = (float)value;
    routeSearchDone = false;
    smoothedThroughIndex = 0;
    collapseEndIndex = 0;
    abstractRouteIndex = 0;
    legStartCell = 0;
    cornerPassCount = 0;
    cornersCutThroughIndex = 0;
    stepCount = 0;
    incompleteLegCount = 0;
    abstractRoute.resize(0, 0);
    superRoute.resize(0, 0);
}
