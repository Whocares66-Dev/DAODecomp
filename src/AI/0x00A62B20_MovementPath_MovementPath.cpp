struct Vector4f {
    float x, y, z, w;
    Vector4f() : x(0), y(0), z(0) {}
};

class MovementParameters {
public:
    int pad0;
};

namespace Pathfinding {
class World {};
class Path {};
}

class MovementPath {
public:
    MovementPath(Pathfinding::World* w, MovementParameters* p);
    int inTheWayState;
    int inTheWayTimerMs;
    bool startsAwayFromMover;
    char pad0[0xc - 0x9];
    Pathfinding::World* world;
    MovementParameters* parameters;
    Pathfinding::Path* path;
    int holdState;
    char pad1[0x20 - 0x1c];
    Vector4f heldWaypoint;
    Vector4f goalPosition;
    Vector4f goalDirection;
    int goalAreaId;
    char pad2[0x60 - 0x54];
    Vector4f startPosition;
    Vector4f startFacing;
    int startAreaId;
    char pad3[0x98 - 0x84];
    int unk98;
    bool failed;
    bool found;
    void Reset();
};

// FUNCTION: 0x00A62B20
MovementPath::MovementPath(Pathfinding::World* w, MovementParameters* p)
    : world(w), parameters(p), path(0), holdState(0), goalAreaId(-1), startAreaId(-1), unk98(0)
{
    failed = false;
    Reset();
}
