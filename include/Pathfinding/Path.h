#pragma once
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "ECBase/ECDynArray.h"
#include "Pathfinding/PathBase.h"
#include "Pathfinding/PathFollower.h"

// The exe expands the waypoint array's destructor inside ~Path (a call to the
// vector's _Tidy 0x0046C760).
namespace std
{
template <> void vector<Vector3>::_Tidy() throw();
}
template <> inline ECBase::ECDynArray<Vector3>::~ECDynArray() throw()
{
}

namespace Pathfinding
{
inline PathBase::~PathBase()
{
}
class Path : public PathBase
{
  public:
    ECBase::ECDynArray<Vector3> waypoints; // +0x70
    PathFollower *waypointExtra;
    Math::Vector4f *barredPosition;
    int nextIndex;
    unsigned char farGoal;
    bool wide; // copied into the search environment's bool (Setup 0x00A4D8E0)
    int GetPointCount();
    void *GetWaypoint(int);
    void SetWaypoint(float *, int);
    Math::Vector4f *GetBarredPosition();
    void RemoveWaypoint(int);
    void RemoveWaypoints(int, int);
    Path();
    ~Path();
    void AddWaypoint(const Vector3 &);
    void InsertWaypoint(float *, int);
    void SetWaypointAndTruncate(float *, int);
    void ClearWaypoints();
    void Free();
    // inline in the engine (MovementPath::Reset): the route and search state back
    // to their start
    __forceinline void Reset()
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
};
} // namespace Pathfinding
