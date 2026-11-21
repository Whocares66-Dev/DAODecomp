#include "../../include/Pathfinding/Path.h"
namespace ECMemory { void __cdecl operator_delete(void*); }
namespace Pathfinding { void PathFollower::Reset() { unk0=-1; moverRadius=0.0f; unk4=-1; } }
// From src/AI/0x006A91C0_Pathfinding_Path_GetPointCount.cpp
// FUNCTION: 0x006A91C0
int Pathfinding::Path::GetPointCount()
{
    Vector3* f = waypoints.first;
    if (f == 0)
        return 0;
    return ((int)waypoints.last - (int)f) / 12;
}

// From src/AI/0x00A47620_Pathfinding_Path_GetWaypoint.cpp
// FUNCTION: 0x00A47620
void* Pathfinding::Path::GetWaypoint(int index)
{
    if (index >= 0 && index < ((ECBase::ECDynArray< ::Vector3>*)&waypoints)->Count())
        return ((ECBase::ECDynArray< ::Vector3>*)&waypoints)->At((unsigned int)index);
    return ::Vector3::Zero();
}

// From src/AI/0x00A47660_Pathfinding_Path_SetWaypoint.cpp
// FUNCTION: 0x00A47660
void Pathfinding::Path::SetWaypoint(float* value, int index)
{
    if (index >= 0 && index < ((ECBase::ECDynArray< ::Vector3>*)&waypoints)->Count()) {
        float* p = (float*)((ECBase::ECDynArray< ::Vector3>*)&waypoints)->At((unsigned int)index);
        p[0] = value[0];
        p[1] = value[1];
        p[2] = value[2];
    }
}

// From src/AI/0x00A476B0_Pathfinding_Path_GetBarredPosition.cpp
// FUNCTION: 0x00A476B0
Math::Vector4f* Pathfinding::Path::GetBarredPosition()
{
    if (barredPosition == 0)
        barredPosition = new Math::Vector4f();
    return barredPosition;
}

// From src/AI/0x00A47AC0_Pathfinding_Path_RemoveWaypoint.cpp
// FUNCTION: 0x00A47AC0
void Pathfinding::Path::RemoveWaypoint(int index)
{
    ((ECBase::ECDynArray<int>*)&waypoints)->RemoveAt(index);
}

// From src/AI/0x00A47AD0_Pathfinding_Path_RemoveWaypoints.cpp
// FUNCTION: 0x00A47AD0
void Pathfinding::Path::RemoveWaypoints(int index, int count)
{
    ((ECBase::ECDynArray<int>*)&waypoints)->RemoveRange(index, count);
}

// From src/AI/0x00A482D0_Pathfinding_Path_Path.cpp
// FUNCTION: 0x00A482D0
Pathfinding::Path::Path()
    : waypoints(0)
{
    barredPosition = 0;
    nextIndex = 0;
    farGoal = 0;
    wide = 0;
    waypointExtra = new PathFollower();
}

// From src/AI/0x00A48380_Pathfinding_Path_AddWaypoint.cpp
// FUNCTION: 0x00A48380
void Pathfinding::Path::AddWaypoint(const Vector3& point)
{
    waypoints.push_back(point);
}

// From src/AI/0x00A48390_Pathfinding_Path_InsertWaypoint.cpp
// FUNCTION: 0x00A48390
void Pathfinding::Path::InsertWaypoint(float *value, int index)
{
    ((ECBase::ECDynArray< ::Vector3>*)&waypoints)->InsertAt(value, index);
}

// From src/AI/0x00A483A0_Pathfinding_Path_SetWaypointAndTruncate.cpp
// FUNCTION: 0x00A483A0
void Pathfinding::Path::SetWaypointAndTruncate(float* value, int index)
{
    if (index >= 0 && index < ((ECBase::ECDynArray< ::Vector3>*)&waypoints)->Count()) {
        ECBase::ECDynArray< ::Vector3>* w = (ECBase::ECDynArray< ::Vector3>*)&waypoints;
        float* p = (float*)w->At((unsigned int)index);
        p[0] = value[0];
        p[1] = value[1];
        p[2] = value[2];
        w->RemoveRange(index + 1, w->Count());
        return;
    }
    ((std::vector<Vector3>*)&waypoints)->push_back(*(Vector3*)value);
}

// From src/AI/0x00A48440_Pathfinding_Path_ClearWaypoints.cpp
// FUNCTION: 0x00A48440
void Pathfinding::Path::ClearWaypoints()
{
    ((Pathfinding::PathFollower*)waypointExtra)->Reset();
    waypoints._Tidy(false);
}

// From src/AI/0x00A48460_Pathfinding_Path_Free.cpp
// FUNCTION: 0x00A48460
void Pathfinding::Path::Free()
{
    nextIndex = 0;
    waypoints._Tidy(true);
    void* extra = waypointExtra;
    if (extra != 0) {
        ((PathFollower*)extra)->~PathFollower();
        ECMemory::operator_delete(extra);
        waypointExtra = 0;
    }
    if (barredPosition != 0) {
        ECMemory::operator_delete(barredPosition);
        barredPosition = 0;
    }
}

// From src/AI/0x00A484C0_Pathfinding_Path_Path.cpp
// FUNCTION: 0x00A484C0
Pathfinding::Path::~Path()
{
    Free();
}


