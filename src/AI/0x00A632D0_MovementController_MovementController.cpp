class MovementAnimController;

namespace Pathfinding {
class World;
}

struct Vector3 {
    __forceinline Vector3(float a = 0.0f, float b = 0.0f, float c = 0.0f) : x(a), y(b), z(c) {}
    float x;
    float y;
    float z;
};

struct Vector4f {
    __forceinline Vector4f(float a = 0.0f, float b = 0.0f, float c = 0.0f) : x(a), y(b), z(c) {}
    float x;
    float y;
    float z;
    float w;
};

class MovementParameters {
public:
    char pad0[0x50];
    MovementParameters();
    ~MovementParameters();
};

class MovementPath {
public:
    char pad0[0xa0];
    MovementPath(Pathfinding::World* w, MovementParameters* p);
};

void* operator_new(unsigned int size);

class MovementController {
public:
    MovementController();
    virtual ~MovementController();
    char pad0[0xc];
    MovementPath* path;
    MovementPath* primaryPath;
    MovementPath* alternatePath;
    bool alternateInUse;
    char pad1[0x20 - 0x1d];
    MovementParameters parameters;
    MovementAnimController* animationController;
    bool visible;
    bool enabled;
    bool stateNotIdle;
    char pad2[0x80 - 0x77];
    Vector4f movementDirection;
    Vector4f desiredFacing;
    Vector4f facing;
    Vector4f groundNormal;
    Vector3 moveTargetPoint;
    char pad4[0xd0 - 0xcc];
    int moveTargetId;
    float speedMultiplier;
    float slopeFactor;
    float speedOffset;
    float speed;
    float targetSpeed;
    float distanceLeft;
    unsigned short appearanceType;
    char pad3[0xf0 - 0xee];
    int state;
    bool driven;
    bool unkF5;
    bool unkF6;
    bool aimAtStrikePoint;
    bool hasMoveTarget;
    bool combatSpeed;
};

// FUNCTION: 0x00A632D0
MovementController::MovementController()
    : path(0), primaryPath(0), alternatePath(0), alternateInUse(false),
      animationController(0), visible(false), enabled(true), stateNotIdle(false),
      movementDirection(), desiredFacing(), facing(), groundNormal(0.0f, 0.0f, 1.0f),
      moveTargetPoint(), moveTargetId(-1), speedMultiplier(1.0f)
{
    appearanceType = 0;
    slopeFactor = 1.0f;
    state = 0;
    driven = false;
    unkF5 = false;
    speedOffset = 0.0f;
    unkF6 = false;
    speed = 0.0f;
    aimAtStrikePoint = false;
    targetSpeed = 0.0f;
    hasMoveTarget = false;
    distanceLeft = 0.0f;
    combatSpeed = false;
    primaryPath = new MovementPath(0, &parameters);
    path = primaryPath;
}

