#include "MovementParameters.h"  // verified class header (tools/adopt.py)
// MovementPath.h carries an older parameter record; retain the verified
// MovementParameters declaration for the controller member and its lifetime.
#define MovementParameters MovementPathParameters
#include "MovementPath.h"  // verified class header (tools/adopt.py)
#undef MovementParameters
class MovementAnimController;

namespace Pathfinding {
class World;
}

void* operator_new(unsigned int size);

// Restore the scalar construction used by controller vectors.
struct ControllerGroundNormal : Vector4f {
    __forceinline ControllerGroundNormal() { z = 1.0f; }
};
struct ControllerTargetPoint : Vector3 {
    __forceinline ControllerTargetPoint() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
class MovementController {
public:
    MovementController();
    virtual ~MovementController();
    // Vector alignment supplies the twelve bytes following the vptr.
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
    ControllerGroundNormal groundNormal;
    ControllerTargetPoint moveTargetPoint;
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
      movementDirection(), desiredFacing(), facing(), groundNormal(),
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
    primaryPath = new MovementPath(0, reinterpret_cast<MovementPathParameters*>(&parameters));
    path = primaryPath;
}

