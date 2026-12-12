#pragma once
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Pathfinding/Waypoint.h"
#include "ECBase/ECDynArray.h"
#include "Pathfinding/PathBase.h"
#include "Pathfinding/PathFollower.h"

namespace Pathfinding
{
class Path : public PathBase
{
  public:
    ECBase::ECDynArray<Waypoint> waypoints; // +0x70
    PathFollower *waypointExtra;
    Math::Vector4f *barredPosition;
    int nextIndex;
    unsigned char farGoal;
    bool wide; // copied into the search environment's bool (Setup 0x00A4D8E0)
    int GetPointCount();
    const Vector3 *GetWaypoint(int);
    void SetWaypoint(const Waypoint &point, int index);
    Math::Vector4f *GetBarredPosition();
    void RemoveWaypoint(int);
    void RemoveWaypoints(int, int);
    Path();
    ~Path();
    void AddWaypoint(const Waypoint &);
    void InsertWaypoint(const Waypoint &point, int index);
    void SetWaypointAndTruncate(const Waypoint &point, int index);
    void ClearWaypoints();
    void Free();
};
} // namespace Pathfinding
