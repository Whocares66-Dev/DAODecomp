// Candidate for 0x00A47AC0 Pathfinding::Path::RemoveWaypoint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECBase {
template <class T>
struct ECDynArray {
    void RemoveAt(int index);
};
}

namespace Pathfinding {
struct Path {
    char pad0[0x70];
    ECBase::ECDynArray<int> waypoints;
    void RemoveWaypoint(int index);
};
}

// FUNCTION: 0x00A47AC0
void Pathfinding::Path::RemoveWaypoint(int index)
{
    waypoints.RemoveAt(index);
}
