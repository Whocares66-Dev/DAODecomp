namespace Pathfinding {
class Path {
public:
    char pad0[0x90];
    Path();
    ~Path();
};
}

struct MovementParameters {
    int pad0[3];
    int unk0C;
};

struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};

class MovementPath {
public:
    int inTheWayState;
    int inTheWayTimerMs;
    bool startsAwayFromMover;
    char pad0[0xc - 0x9];
    void* world;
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
    char pad3[0x94 - 0x84];
    int targetId;
    char pad4[0x9d - 0x98];
    bool found;
    void Reset();
};

static inline void ClearLocation(Vector4f& pos, Vector4f& dir, int& area)
{
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    dir.x = 0.0f;
    dir.y = 0.0f;
    dir.z = 0.0f;
    area = -1;
}

// FUNCTION: 0x00A62890
void MovementPath::Reset()
{
    inTheWayState = 0;
    inTheWayTimerMs = 0;
    startsAwayFromMover = false;
    found = false;
    targetId = 0;
    if (path != 0) {
        delete path;
        path = 0;
    }
    path = new Pathfinding::Path();
    ClearLocation(goalPosition, goalDirection, goalAreaId);
    ClearLocation(startPosition, startFacing, startAreaId);
}
