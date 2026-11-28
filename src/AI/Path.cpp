#include "Pathfinding/Path.h"
template <> void ECBase::ECDynArray<Vector3>::Clear(bool);
namespace Pathfinding
{
void PathFollower::Reset()
{
    unk0 = -1;
    moverRadius = 0.0f;
    unk4 = -1;
}
} // namespace Pathfinding
static __forceinline int PointCount(ECBase::ECDynArray<Vector3> &a)
{
    Vector3 *f = a.RawFirst();
    if (f == 0)
        return 0;
    return (int)(a.RawLast() - f);
}

// From src/AI/0x006A91C0_Pathfinding_Path_GetPointCount.cpp
// FUNCTION: 0x006A91C0
int Pathfinding::Path::GetPointCount()
{
    Vector3 *f = waypoints.RawFirst();
    if (f == 0)
        return 0;
    return (int)(waypoints.RawLast() - f);
}

// From src/AI/0x00A47620_Pathfinding_Path_GetWaypoint.cpp
// FUNCTION: 0x00A47620
#pragma inline_depth(0)
void *Pathfinding::Path::GetWaypoint(int index)
{
    if (index >= 0)
    {
        ECBase::ECDynArray<Vector3> *a = &waypoints;
        Vector3 *f = a->RawFirst();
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
void Pathfinding::Path::AddWaypoint(const Vector3 &point)
{
    waypoints.push_back(point);
}

// From src/AI/0x00A48390_Pathfinding_Path_InsertWaypoint.cpp
// FUNCTION: 0x00A48390
void Pathfinding::Path::InsertWaypoint(float *value, int index)
{
    waypoints.InsertAt(*(Vector3 *)value, index);
}

// From src/AI/0x00A483A0_Pathfinding_Path_SetWaypointAndTruncate.cpp
// FUNCTION: 0x00A483A0
void Pathfinding::Path::SetWaypointAndTruncate(float *value, int index)
{
    if (index >= 0 && index < PointCount(waypoints))
    {
        ECBase::ECDynArray<Vector3> *w = &waypoints;
        float *p = (float *)w->At((unsigned int)index);
        p[0] = value[0];
        p[1] = value[1];
        p[2] = value[2];
        w->RemoveRange(index + 1, PointCount(*w));
        return;
    }
    waypoints.push_back(*(Vector3 *)value);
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
