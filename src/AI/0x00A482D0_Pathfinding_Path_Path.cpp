// Candidate for 0x00A482D0 Pathfinding::Path::Path.

namespace std {
template <class T>
struct vector {
    int pad0[4];
    vector(unsigned int n);
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

namespace Pathfinding {
class PathBase {
public:
    char pad0[0x70];
    PathBase();
    ~PathBase();
};

class PathFollower {
public:
    char pad0[0x34];
    PathFollower();
};

class Path : public PathBase {
public:
    std::vector<void*> waypoints;   // +0x70
    void* waypointExtra;            // +0x80
    void* barredPosition;           // +0x84
    int nextIndex;                  // +0x88
    unsigned char farGoal;          // +0x8C
    unsigned char wide;             // +0x8D
    Path();
    ~Path();
};
}

// FUNCTION: 0x00A482D0
Pathfinding::Path::Path()
    : waypoints(0)
{
    barredPosition = 0;
    nextIndex = 0;
    farGoal = 0;
    wide = 0;
    waypointExtra = new PathFollower();
}
