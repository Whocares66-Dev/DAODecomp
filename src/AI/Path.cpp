// The original translation unit of the object 0x00A474A0..0x00A48570 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include "Pathfinding/Path.h"
#include "Pathfinding/PathBase.h"
#include "Pathfinding/PathFollower.h"
#include <stddef.h>

static __forceinline int PointCount(ECBase::ECDynArray<Pathfinding::Waypoint> &a)
{
    Pathfinding::Waypoint *f = a.RawFirst();
    if (f == 0)
        return 0;
    return (int)(a.RawLast() - f);
}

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

namespace Pathfinding
{
// FUNCTION: 0x00A474A0
void PathFollower::Reset()
{
    currentNode = -1;
    moverRadius = 0.0f;
    targetNode = -1;
}

} // namespace Pathfinding

// FUNCTION: 0x00A47520 ECBase::ECDynArray<?>::At

// From src/AI/0x00A47620_Pathfinding_Path_GetWaypoint.cpp
// FUNCTION: 0x00A47620

#pragma inline_depth(0)

void *Pathfinding::Path::GetWaypoint(int index)
{
    if (index >= 0)
    {
        ECBase::ECDynArray<Waypoint> *a = &waypoints;
        Waypoint *f = a->RawFirst();
        int count;
        if (f == 0)
            count = 0;
        else
            count = (int)(a->RawLast() - f);
        if (index < count)
            return a->At((unsigned int)index);
    }
    return const_cast<Vector3 *>(&Vector3::Zero());
}

#pragma inline_depth()

// From src/AI/0x00A47660_Pathfinding_Path_SetWaypoint.cpp
// FUNCTION: 0x00A47660
void Pathfinding::Path::SetWaypoint(float *value, int index)
{
    if (index >= 0 && index < PointCount(waypoints))
    {
        float *p = (float *)waypoints.At((unsigned int)index);
        p[0] = value[0];
        p[1] = value[1];
        p[2] = value[2];
    }
}

// From src/AI/0x00A476B0_Pathfinding_Path_GetBarredPosition.cpp
// FUNCTION: 0x00A476B0
Math::Vector4f *Pathfinding::Path::GetBarredPosition()
{
    if (barredPosition == 0)
        barredPosition = new Math::Vector4f(0.0f, 0.0f, 0.0f);
    return barredPosition;
}

// From src/AI/0x00A477B0_Pathfinding_PathBase_PathBase.cpp
// FUNCTION: 0x00A477B0 Pathfinding::PathBase::~PathBase
// From src/AI/0x00A477F0_Pathfinding_PathFollower_PathFollower.cpp
// FUNCTION: 0x00A477F0
Pathfinding::PathFollower::~PathFollower()
{
}

// FUNCTION: 0x00A479A0 ECBase::ECDynArray<?>::RemoveRange

// From src/AI/0x00A47AC0_Pathfinding_Path_RemoveWaypoint.cpp
// FUNCTION: 0x00A47AC0
void Pathfinding::Path::RemoveWaypoint(int index)
{
    waypoints.RemoveAt(index);
}

// From src/AI/0x00A47AD0_Pathfinding_Path_RemoveWaypoints.cpp
// FUNCTION: 0x00A47AD0
void Pathfinding::Path::RemoveWaypoints(int index, int count)
{
    waypoints.RemoveRange(index, count);
}

// From src/AI/0x00A47FC0_Pathfinding_PathFollower_PathFollower.cpp
// FUNCTION: 0x00A47FC0
Pathfinding::PathFollower::PathFollower()
    : currentNode(-1), targetNode(-1), moverRadius(0.0f), elapsedTime(0.0f), list14(0), list24(0)
{
}

// FUNCTION: 0x00A480A0 ECBase::ECDynArray<?>::InsertAt

// From src/AI/0x00A48220_Pathfinding_PathBase_PathBase.cpp
// FUNCTION: 0x00A48220
Pathfinding::PathBase::PathBase() : startPosition(0.0f, 0.0f, 0.0f), goalPosition(0.0f, 0.0f, 0.0f)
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
    abstractRoute.resize(0, 0);
    superRoute.resize(0, 0);
}

// From src/AI/0x00A482D0_Pathfinding_Path_Path.cpp
// FUNCTION: 0x00A482D0
Pathfinding::Path::Path() : waypoints(0)
{
    barredPosition = 0;
    nextIndex = 0;
    farGoal = 0;
    wide = 0;
    waypointExtra = new PathFollower();
}

// From src/AI/0x00A48380_Pathfinding_Path_AddWaypoint.cpp
// FUNCTION: 0x00A48380
void Pathfinding::Path::AddWaypoint(const Waypoint &point)
{
    waypoints.push_back(point);
}

// From src/AI/0x00A48390_Pathfinding_Path_InsertWaypoint.cpp
// FUNCTION: 0x00A48390
void Pathfinding::Path::InsertWaypoint(float *value, int index)
{
    waypoints.InsertAt(*(Waypoint *)value, index);
}

// From src/AI/0x00A483A0_Pathfinding_Path_SetWaypointAndTruncate.cpp
// FUNCTION: 0x00A483A0
void Pathfinding::Path::SetWaypointAndTruncate(float *value, int index)
{
    if (index >= 0 && index < PointCount(waypoints))
    {
        ECBase::ECDynArray<Waypoint> *w = &waypoints;
        float *p = (float *)w->At((unsigned int)index);
        p[0] = value[0];
        p[1] = value[1];
        p[2] = value[2];
        w->RemoveRange(index + 1, PointCount(*w));
        return;
    }
    waypoints.push_back(*(Waypoint *)value);
}

// From src/AI/0x00A48440_Pathfinding_Path_ClearWaypoints.cpp
// FUNCTION: 0x00A48440
void Pathfinding::Path::ClearWaypoints()
{
    waypointExtra->Reset();
    waypoints.Clear(false);
}

// From src/AI/0x00A48460_Pathfinding_Path_Free.cpp
// FUNCTION: 0x00A48460
void Pathfinding::Path::Free()
{
    nextIndex = 0;
    waypoints.Clear(true);
    PathFollower *extra = waypointExtra;
    if (extra != 0)
    {
        extra->~PathFollower();
        ::operator delete(extra);
        waypointExtra = 0;
    }
    if (barredPosition != 0)
    {
        ::operator delete(barredPosition);
        barredPosition = 0;
    }
}

// From src/AI/0x00A484C0_Pathfinding_Path_Path.cpp
// FUNCTION: 0x00A484C0
Pathfinding::Path::~Path()
{
    Free();
}

// The waypoint array's members and copies, emitted by this unit (the element's own operator= copies with fld/fstp;
// At 0x00A47520 is the only reader of the array's s_default 0x00C4C0C4)
// FUNCTION: 0x00A47520 ECBase::ECDynArray<Pathfinding::Waypoint>::At
template void *ECBase::ECDynArray<Pathfinding::Waypoint>::At(unsigned int);

// FUNCTION: 0x00A47560 std::_Copy_opt<Pathfinding::Waypoint *,Pathfinding::Waypoint *>
template Pathfinding::Waypoint *std::_Copy_opt<Pathfinding::Waypoint *, Pathfinding::Waypoint *>(
    Pathfinding::Waypoint *, Pathfinding::Waypoint *, Pathfinding::Waypoint *, std::random_access_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

// FUNCTION: 0x00A475C0 std::_Copy_backward_opt<Pathfinding::Waypoint *,Pathfinding::Waypoint *>
template Pathfinding::Waypoint *std::_Copy_backward_opt<Pathfinding::Waypoint *, Pathfinding::Waypoint *>(
    Pathfinding::Waypoint *, Pathfinding::Waypoint *, Pathfinding::Waypoint *, std::random_access_iterator_tag,
    std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

// FUNCTION: 0x00A476F0 std::_Fill<Pathfinding::Waypoint *,Pathfinding::Waypoint>
template void std::_Fill<Pathfinding::Waypoint *, Pathfinding::Waypoint>(Pathfinding::Waypoint *,
                                                                         Pathfinding::Waypoint *,
                                                                         const Pathfinding::Waypoint &);

// FUNCTION: 0x00A47750 stdext::_Unchecked_move_backward<Pathfinding::Waypoint *,Pathfinding::Waypoint *>
template Pathfinding::Waypoint *stdext::_Unchecked_move_backward<Pathfinding::Waypoint *, Pathfinding::Waypoint *>(
    Pathfinding::Waypoint *, Pathfinding::Waypoint *, Pathfinding::Waypoint *);

// FUNCTION: 0x00A478E0 ECBase::ECDynArray<Pathfinding::Waypoint>::RemoveAt
template void ECBase::ECDynArray<Pathfinding::Waypoint>::RemoveAt(unsigned int);

// FUNCTION: 0x00A479A0 ECBase::ECDynArray<Pathfinding::Waypoint>::RemoveRange
template void ECBase::ECDynArray<Pathfinding::Waypoint>::RemoveRange(unsigned int, unsigned int);

// FUNCTION: 0x00A480A0 ECBase::ECDynArray<Pathfinding::Waypoint>::InsertAt
template void ECBase::ECDynArray<Pathfinding::Waypoint>::InsertAt(const Pathfinding::Waypoint &, unsigned int);

// FUNCTION: 0x00A48130 ECBase::ECDynArray<Pathfinding::Waypoint>::Clear
template void ECBase::ECDynArray<Pathfinding::Waypoint>::Clear(bool);
