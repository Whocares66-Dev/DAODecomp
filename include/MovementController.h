#pragma once
// MovementController: a creature's movement state, embedded in CCCreature at +0xA30 (structs.csv: 0x100 bytes).
// 16-aligned through its Math::Vector4f members. Offsets from its constructor 0x00A632D0 (MATCH) and its users.
#include <stddef.h>
#include "Math/Vector4f.h"

class MovementPath;
class MovementAnimController;
struct MovementUpdate;

class MovementController {
public:
    MovementController();  // 0x00A632D0
    virtual ~MovementController();
    bool IsMoving();
    int GetPathPointCount();
    bool Update(MovementUpdate* update);

    MovementPath* path;                 // +0x10
    MovementPath* primaryPath;          // +0x14
    MovementPath* alternatePath;        // +0x18
    bool alternateInUse;                // +0x1C
    char pad_1D[0x20 - 0x1D];
    // +0x20: MovementParameters parameters (0x50 bytes, MovementParameters.h), not declared here while MovementPath.h
    // carries an older record of the same name.
    char parametersStorage[0x70 - 0x20];
    MovementAnimController* animationController;  // +0x70
    bool visible;                       // +0x74
    bool enabled;                       // +0x75
    bool stateNotIdle;                  // +0x76
    char pad_77[0x80 - 0x77];
    Math::Vector4f movementDirection;   // +0x80
    Math::Vector4f desiredFacing;       // +0x90
    Math::Vector4f facing;              // +0xA0
    Math::Vector4f groundNormal;        // +0xB0
    float moveTargetPoint[3];           // +0xC0
    char pad_CC[0xD0 - 0xCC];
    int moveTargetId;                   // +0xD0
    float speedMultiplier;              // +0xD4
    float slopeFactor;                  // +0xD8
    float speedOffset;                  // +0xDC
    float speed;                        // +0xE0
    float targetSpeed;                  // +0xE4
    float distanceLeft;                 // +0xE8
    unsigned short appearanceType;      // +0xEC
    char pad_EE[0xF0 - 0xEE];
    int state;                          // +0xF0
    bool driven;                        // +0xF4
    bool unkF5;                         // +0xF5
    bool unkF6;                         // +0xF6
    bool aimAtStrikePoint;              // +0xF7
    bool hasMoveTarget;                 // +0xF8
    bool combatSpeed;                   // +0xF9
};

typedef char MovementController_path_at_0x10[offsetof(MovementController, path) == 0x10 ? 1 : -1];
typedef char MovementController_movementDirection_at_0x80[offsetof(MovementController, movementDirection) == 0x80 ? 1 : -1];
typedef char MovementController_moveTargetId_at_0xD0[offsetof(MovementController, moveTargetId) == 0xD0 ? 1 : -1];
typedef char MovementController_state_at_0xF0[offsetof(MovementController, state) == 0xF0 ? 1 : -1];
typedef char MovementController_size_0x100[sizeof(MovementController) == 0x100 ? 1 : -1];
