// Candidate for 0x00A625F0 MovementPath::SetNextWaypoint. Check: python tools/daocheck.py <this file>

namespace Pathfinding {
class Path {
public:
    int pad0[0x88 / 4];
    int nextIndex;
};
}

class MovementPath {
public:
    char pad0[0x14];
    Pathfinding::Path* path;
    void SetNextWaypoint(int index);
};

// FUNCTION: 0x00A625F0
void MovementPath::SetNextWaypoint(int index)
{
    if (path != 0) {
        path->nextIndex = index;
    }
}
