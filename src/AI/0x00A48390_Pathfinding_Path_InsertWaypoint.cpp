// Candidate for 0x00A48390 Pathfinding::Path::InsertWaypoint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECBase {
struct ECDynArray {
    void InsertAt(float *value, int index);
};
}

namespace Pathfinding {
struct Path {
    int pad0[0x70 / 4];
    ECBase::ECDynArray waypoints;
    void InsertWaypoint(float *value, int index);
};
}

// FUNCTION: 0x00A48390
void Pathfinding::Path::InsertWaypoint(float *value, int index)
{
    waypoints.InsertAt(value, index);
}
