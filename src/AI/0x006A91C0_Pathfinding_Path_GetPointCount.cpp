// Candidate for 0x006A91C0 Pathfinding::Path::GetPointCount.

namespace Pathfinding {
struct Vector3 {
    float x, y, z;
};

struct Path {
    int pad0[0x1D];                 // +0x00 .. +0x74
    Vector3* first;                 // +0x74 (waypoints.first)
    Vector3* last;                  // +0x78 (waypoints.last)
    int GetPointCount();
};
}

// FUNCTION: 0x006A91C0
int Pathfinding::Path::GetPointCount()
{
    Vector3* f = first;
    if (f == 0)
        return 0;
    return ((int)last - (int)f) / 12;
}
