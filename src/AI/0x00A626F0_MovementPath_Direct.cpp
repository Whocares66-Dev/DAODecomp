struct Vector4f {
    float x, y, z, w;
};

class MovementParameters {
public:
    int pad0;
    float unk4;
};

namespace Pathfinding {
struct PathData {
    int pad0[2];
    float unk8;
};

class World {
public:
    bool CanWalkStraight(void* location, void* goal, int flagA, int flagB);
};

class Path {
public:
    char pad0[0x80];
    PathData* data80;
};
}

class MovementPath {
public:
    char pad0[0xc];
    Pathfinding::World* world;
    MovementParameters* parameters;
    Pathfinding::Path* path;
    char pad1[0x30 - 0x18];
    Vector4f goalPosition;
    char pad2[0x60 - 0x40];
    Vector4f startPosition;
    bool Direct(int a, int b);
};

// FUNCTION: 0x00A626F0
bool MovementPath::Direct(int a, int b)
{
    bool result = false;
    if (world != 0) {
        path->data80->unk8 = parameters->unk4;
        result = world->CanWalkStraight(&startPosition, &goalPosition, a, b);
    }
    return result;
}
