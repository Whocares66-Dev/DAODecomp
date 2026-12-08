#pragma once
// MovementController: a creature's movement state, embedded in CCCreature at
// +0xA30 (structs.csv: 0x100 bytes). 16-aligned through its Math::Vector4f
// members. Offsets from its constructor 0x00A632D0 (MATCH) and its users.
#include <stddef.h>
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "MovementParameters.h"

class MovementPath;
class MovementAnimController;
struct AnimationEvent;
typedef AnimationEvent AnimEvent;
class AnimBase;
class CCArea;
class CCObject;

// MovementUpdate: a frame's movement input (Update 0x00A644E0 and its helpers
// read it; CCCreature::BuildModel 0x006BDC70 builds one on the stack for
// CreateAnimController, its three vectors zeroed (x, y, z) at construction).
struct __declspec(align(16)) MovementUpdate
{
    Math::Vector4f position;  // +0x00
    Math::Vector4f direction; // +0x10
    Math::Vector4f ground;    // +0x20
    int milliseconds;         // +0x30
    CCArea *area;             // +0x34 (BuildModel stores GetArea())
    CCObject *target;         // +0x38
    MovementUpdate() : position(0.0f, 0.0f, 0.0f), direction(0.0f, 0.0f, 0.0f), ground(0.0f, 0.0f, 0.0f)
    {
    }
};

class MovementController
{
  public:
    MovementController();                                      // 0x00A632D0
    virtual ~MovementController();                             // 0x00A63020
    int GetPathPointCount();                                   // 0x006A95D0
    void ClearMoveTarget();                                    // 0x00742D30
    int HasAlternatePath();                                    // 0x007A23A0
    void SetDesiredDirection(Math::Vector4f *vector);                    // 0x007A23C0
    void SetMoveTarget(int targetId, bool flag);               // 0x007A3400
    Math::Vector4f *GetWaypoint(Math::Vector4f *out, int index);                  // 0x00A62FD0
    Math::Vector4f *GetNextWaypoint(Math::Vector4f *out);                         // 0x00A62FF0
    void ReleaseAnimController();                              // 0x00A630C0
    unsigned char IsMoving();                                  // 0x00A630E0
    float StepLength(int ms);                                  // 0x00A63100
    float GetSpeed();                                          // 0x00A63120
    void SetCombatSpeed(bool combat);                          // 0x00A631D0
    bool OnAnimEvent(AnimEvent *event);                        // 0x00A631F0
    void AdoptAlternatePath();                                 // 0x00A63210
    void CreateAlternatePath();                                // 0x00A63240
    void SelectPrimaryPath();                                  // 0x00A632C0
    float SlopeFactor(float speed, float *dir);                // 0x00A63450
    void PushAnimInput(MovementUpdate *update);                       // 0x00A63520
    void UpdateSpeed(int dt, float dist);                      // 0x00A635D0
    float StopClipTravelLeft();                                // 0x00A636B0
    Math::Vector4f *DirectionToTarget(Math::Vector4f *out, MovementUpdate *input); // 0x00A63770
    void SetState(int state);                                  // 0x00A63800
    void SetDesiredFacing(float *dir);                         // 0x00A638B0
    void SetDesiredFacing(const Vector3 &dir);                 // 0x00A638B0
    void SetMoving(bool moving);                               // 0x00A639C0
    void CreateAnimController(MovementUpdate *update, AnimBase *anim,
                              unsigned char gender);  // 0x00A639F0
    void RequestStop();                               // 0x00A63AC0
    void HardStop();                                  // 0x00A63AF0
    void TurnTowardMovement(MovementUpdate *frame);   // 0x00A63B20
    void UpdateAnimController(MovementUpdate *frame); // 0x00A63CE0
    void SetAppearanceType(unsigned short appearanceType,
                           unsigned char gender); // 0x00A63D10
    void StepPosition(MovementUpdate *frame);     // 0x00A63D50
    bool AdvanceWaypoint();                       // 0x00A63E10
    float DistanceToEnd(MovementUpdate *frame);   // 0x00A63E80
    bool AdvanceAlongPath(CCArea *area, float step, Math::Vector4f *pos,
                          Math::Vector4f *dir); // 0x00A63F40
    void FollowPath(MovementUpdate *frame);     // 0x00A64350
    bool Update(MovementUpdate *update);        // 0x00A644E0

    MovementPath *path;          // +0x10
    MovementPath *primaryPath;   // +0x14
    MovementPath *alternatePath; // +0x18
    bool alternateInUse;         // +0x1C
    char pad_1D[0x20 - 0x1D];
    MovementParameters parameters;               // +0x20 (0x50 bytes)
    MovementAnimController *animationController; // +0x70
    bool visible;                                // +0x74
    bool enabled;                                // +0x75
    bool stateNotIdle;                           // +0x76
    char pad_77[0x80 - 0x77];
    Math::Vector4f movementDirection; // +0x80
    Math::Vector4f desiredFacing;     // +0x90
    Math::Vector4f facing;            // +0xA0
    Math::Vector4f groundNormal;      // +0xB0
    Vector3 moveTargetPoint;          // +0xC0
    char pad_CC[0xD0 - 0xCC];
    int moveTargetId;              // +0xD0
    float speedMultiplier;         // +0xD4
    float slopeFactor;             // +0xD8
    float speedOffset;             // +0xDC
    float speed;                   // +0xE0
    float targetSpeed;             // +0xE4
    float distanceLeft;            // +0xE8
    unsigned short appearanceType; // +0xEC
    char pad_EE[0xF0 - 0xEE];
    int state;             // +0xF0
    bool driven;           // +0xF4
    bool suppressRun;      // +0xF5
    bool isRunning;        // +0xF6
    bool aimAtStrikePoint; // +0xF7
    bool hasMoveTarget;    // +0xF8
    bool combatSpeed;      // +0xF9
};

typedef char MovementController_path_at_0x10[offsetof(MovementController, path) == 0x10 ? 1 : -1];
typedef char
    MovementController_movementDirection_at_0x80[offsetof(MovementController, movementDirection) == 0x80 ? 1 : -1];
typedef char MovementController_moveTargetId_at_0xD0[offsetof(MovementController, moveTargetId) == 0xD0 ? 1 : -1];
typedef char MovementController_state_at_0xF0[offsetof(MovementController, state) == 0xF0 ? 1 : -1];
typedef char MovementController_size_0x100[sizeof(MovementController) == 0x100 ? 1 : -1];
