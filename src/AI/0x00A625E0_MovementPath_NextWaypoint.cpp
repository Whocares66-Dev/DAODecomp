// Candidate for 0x00A625E0 MovementPath::NextWaypoint. Check: python tools/daocheck.py <this file>

namespace Pathfinding {
class Path {
public:
    int pad0[0x88 / 4];
    int unk88;
};
}

class MovementPath {
public:
    char pad0[0x14];
    Pathfinding::Path* path;
    int NextWaypoint();
};

// FUNCTION: 0x00A625E0
int MovementPath::NextWaypoint()
{
    int result = 0;
    if (path != 0) {
        result = path->unk88;
    }
    return result;
}
