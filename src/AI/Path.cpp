// The original translation unit of the object 0x00A474A0..0x00A48570 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AIPCH.h"
#include "Pathfinding/Path.h"

extern template ECBase::ECDynArray<void *>::ECDynArray(unsigned int);
extern template ECBase::ECDynArray<float>::ECDynArray(unsigned int);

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
// FUNCTION: 0x00A47560 std::_Copy_opt<Pathfinding::Waypoint *,Pathfinding::Waypoint *>
// FUNCTION: 0x00A475C0 std::_Copy_backward_opt<Pathfinding::Waypoint *,Pathfinding::Waypoint *>

// From src/AI/0x00A47620_Pathfinding_Path_GetWaypoint.cpp
// FUNCTION: 0x00A47620
Vector3 *Pathfinding::Path::GetWaypoint(int index)
{
    if (index >= 0 && index < static_cast<int>(waypoints.size()))
        return waypoints.At(index);
    return const_cast<Vector3 *>(&Vector3::Zero());
}


// From src/AI/0x00A47660_Pathfinding_Path_SetWaypoint.cpp
// FUNCTION: 0x00A47660
void Pathfinding::Path::SetWaypoint(float *value, int index)
{
    if (index >= 0 && index < static_cast<int>(waypoints.size()))
    {
        Waypoint *p = waypoints.At(index);
        p->x = value[0];
        p->y = value[1];
        p->z = value[2];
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

// FUNCTION: 0x00A476F0 std::_Fill<Pathfinding::Waypoint *,Pathfinding::Waypoint>
// FUNCTION: 0x00A47750 stdext::_Unchecked_move_backward<Pathfinding::Waypoint *,Pathfinding::Waypoint *>
// From src/AI/0x00A477B0_Pathfinding_PathBase_PathBase.cpp
// FUNCTION: 0x00A477B0 Pathfinding::PathBase::~PathBase
// From src/AI/0x00A477F0_Pathfinding_PathFollower_PathFollower.cpp
// FUNCTION: 0x00A477F0
Pathfinding::PathFollower::~PathFollower()
{
}

// FUNCTION: 0x00A478E0 ECBase::ECDynArray<Pathfinding::Waypoint>::RemoveAt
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
// FUNCTION: 0x00A48130 ECBase::ECDynArray<Pathfinding::Waypoint>::Clear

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
    abstractRoute.resize(0);
    superRoute.resize(0);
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
    if (index >= 0 && index < static_cast<int>(waypoints.size()))
    {
        Waypoint *p = waypoints.At(index);
        p->x = value[0];
        p->y = value[1];
        p->z = value[2];
        waypoints.RemoveRange(index + 1, static_cast<int>(waypoints.size()));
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
    if (waypointExtra != 0)
    {
        delete waypointExtra;
        waypointExtra = 0;
    }
    if (barredPosition != 0)
    {
        delete barredPosition;
        barredPosition = 0;
    }
}

// From src/AI/0x00A484C0_Pathfinding_Path_Path.cpp
// FUNCTION: 0x00A484C0
Pathfinding::Path::~Path()
{
    Free();
}
