namespace Math { struct Vector4f; }

namespace Pathfinding {
class PathFollower {
public:
    int unk0;
    int unk4;
    float moverRadius;
};

class Path {
public:
    char pad0[0x80];
    PathFollower* waypointExtra;
    char pad1[0x8c - 0x84];
    unsigned char farGoal;
    unsigned char wide;
};

class World {
public:
    float GetCellSize(int areaId);
    int Step(const Math::Vector4f& start, const Math::Vector4f& goal, unsigned int params, Path** pathPtr, float timeLimit);
};
}

struct MovementParameters {
    int moverId;
    float radius;

    __forceinline float GetRadius() const { return radius; }
};

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class MovementPath {
public:
    char pad0[0xc];
    Pathfinding::World* world;
    MovementParameters* parameters;
    Pathfinding::Path* path;
    char pad1[0x30 - 0x18];
    Math::Vector4f goalPosition;
    char pad2[0x60 - 0x40];
    Math::Vector4f startPosition;
    char pad3[0x80 - 0x70];
    int startAreaId;
    static bool IsGoalFarFromCameraFocus(MovementPath* movementPath);
    int Step(float timeLimit);
};

// FUNCTION: 0x00A62640
int MovementPath::Step(float timeLimit)
{
    int result = 5;
    Pathfinding::Path* local = path;
    if (world != 0) {
        local->farGoal = IsGoalFarFromCameraFocus(this);
        local->waypointExtra->moverRadius = parameters->radius;
        if (parameters->GetRadius() > world->GetCellSize(startAreaId)) {
            local->wide = true;
        }
        unsigned int mover = parameters->moverId;
        result = world->Step(startPosition, goalPosition, mover, &local, timeLimit);
    }
    return result;
}
