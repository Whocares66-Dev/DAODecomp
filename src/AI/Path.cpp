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

// FUNCTION: 0x00A474C0 std::_Allocate<Pathfinding::Waypoint>
// FUNCTION: 0x00A47520 ECBase::ECDynArray<Pathfinding::Waypoint>::At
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
void Pathfinding::Path::SetWaypoint(const Waypoint &point, int index)
{
    if (index >= 0 && index < static_cast<int>(waypoints.size()))
    {
        *waypoints.At(index) = point;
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
// FUNCTION: 0x00A47720 std::_Uninit_copy<Pathfinding::Waypoint *,Pathfinding::Waypoint *,std::allocator<Pathfinding::Waypoint>>
// FUNCTION: 0x00A47750 stdext::_Unchecked_move_backward<Pathfinding::Waypoint *,Pathfinding::Waypoint *>
// FUNCTION: 0x00A47780 std::_Uninit_fill_n<Pathfinding::Waypoint *,unsigned int,Pathfinding::Waypoint,std::allocator<Pathfinding::Waypoint>>
// FUNCTION: 0x00A477B0 Pathfinding::PathBase::~PathBase

// FUNCTION: 0x00A477F0
Pathfinding::PathFollower::~PathFollower()
{
}

// FUNCTION: 0x00A47810 std::vector<Pathfinding::Waypoint>::erase
// FUNCTION: 0x00A47870 std::vector<Pathfinding::Waypoint>::_Ufill
// FUNCTION: 0x00A478B0 std::vector<Pathfinding::Waypoint>::_Ucopy<Pathfinding::Waypoint *>
// FUNCTION: 0x00A478E0 ECBase::ECDynArray<Pathfinding::Waypoint>::RemoveAt
// FUNCTION: 0x00A479A0 ECBase::ECDynArray<Pathfinding::Waypoint>::RemoveRange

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

// FUNCTION: 0x00A47AE0 std::vector<Pathfinding::Waypoint>::_Insert_n
// FUNCTION: 0x00A47D90 std::vector<Pathfinding::Waypoint>::insert
// FUNCTION: 0x00A47E40 std::vector<Pathfinding::Waypoint>::resize
// FUNCTION: 0x00A47F20 std::vector<Pathfinding::Waypoint>::push_back

// FUNCTION: 0x00A47FC0
Pathfinding::PathFollower::PathFollower()
    : currentNode(-1), targetNode(-1), moverRadius(0.0f), elapsedTime(0.0f), list14(0), list24(0)
{
}

// FUNCTION: 0x00A48030 ECBase::ECDynArray<Pathfinding::Waypoint>::ECDynArray
// FUNCTION: 0x00A480A0 ECBase::ECDynArray<Pathfinding::Waypoint>::InsertAt
// FUNCTION: 0x00A48130 ECBase::ECDynArray<Pathfinding::Waypoint>::Clear

// From src/AI/0x00A48220_Pathfinding_PathBase_PathBase.cpp
// FUNCTION: 0x00A48220
Pathfinding::PathBase::PathBase() : startPosition(0.0f, 0.0f, 0.0f), goalPosition(0.0f, 0.0f, 0.0f)
{
    Reset();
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
void Pathfinding::Path::InsertWaypoint(const Waypoint &point, int index)
{
    waypoints.InsertAt(point, index);
}

// From src/AI/0x00A483A0_Pathfinding_Path_SetWaypointAndTruncate.cpp
// FUNCTION: 0x00A483A0
void Pathfinding::Path::SetWaypointAndTruncate(const Waypoint &point, int index)
{
    if (index >= 0 && index < static_cast<int>(waypoints.size()))
    {
        *waypoints.At(index) = point;
        waypoints.RemoveRange(index + 1, static_cast<int>(waypoints.size()));
        return;
    }
    waypoints.push_back(point);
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
