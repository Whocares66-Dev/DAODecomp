// Candidate for 0x00A47AD0 Pathfinding::Path::RemoveWaypoints. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void RemoveRange(int index, int count);
};
}

namespace Pathfinding {
class Path {
public:
    int pad0[0x1C];                       // +0x00 .. +0x70
    ECBase::ECDynArray<int> waypoints;    // +0x70
    void RemoveWaypoints(int index, int count);
};
}

// FUNCTION: 0x00A47AD0
void Pathfinding::Path::RemoveWaypoints(int index, int count)
{
    waypoints.RemoveRange(index, count);
}
