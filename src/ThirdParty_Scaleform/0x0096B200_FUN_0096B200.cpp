// Candidate for 0x00A62610 MovementPath::ClearWaypoints. Check: python tools/daocheck.py <this file>

namespace Pathfinding {
class Path {
public:
    void ClearWaypoints();
};
}

class MovementPath {
public:
    char pad0[0x1b0];
    Pathfinding::Path* path;
    void ClearWaypoints();
};

// FUNCTION: 0x0096B200
void MovementPath::ClearWaypoints()
{
    if (path != 0) {
        path->ClearWaypoints();
    }
}
