// Candidate for 0x00A62620 MovementPath::GetWaypoint. Check: python tools/daocheck.py <this file>

namespace Pathfinding {
class Path {
public:
    void* GetWaypoint(int index);
};
}

class Vector3 {
public:
    void* CopyXYZ(void* src);
};

class MovementPath {
public:
    char pad0[0x14];
    Pathfinding::Path* path;
    void* GetWaypoint(void* out, int index);
};

// FUNCTION: 0x00A62620
void* MovementPath::GetWaypoint(void* out, int index)
{
    void* src = path->GetWaypoint(index);
    ((Vector3*)out)->CopyXYZ(src);
    return out;
}
