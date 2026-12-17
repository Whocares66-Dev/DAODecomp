#pragma once
// MovementController: a creature's movement state, embedded in CCCreature at +0xA30 (0x100 bytes). 16-aligned through
// its Math::Vector4f members. Offsets from its constructor 0x00A632D0 (MATCH) and its users.
#include <stddef.h>
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Pathfinding/Vector4f.h"
#include "MoveUpdateFrame.h"
#include "MovementParameters.h"

class MovementPath;
class MovementAnimController;
struct AnimEvent;
class AnimBase;

class MovementController
{
  public:
    MovementController();                                                           // 0x00A632D0
    virtual ~MovementController();                                                  // 0x00A63020
    int GetPathPointCount();                                                        // 0x006A95D0
    void ClearMoveTarget();                                                         // 0x00742D30
    int HasAlternatePath();                                                         // 0x007A23A0
    void SetDesiredDirection(Math::Vector4f *vector);                               // 0x007A23C0
    void SetMoveTarget(int targetId, bool flag);                                    // 0x007A3400
    Math::Vector4f *GetWaypoint(Math::Vector4f *out, int index);                    // 0x00A62FD0
    Math::Vector4f *GetNextWaypoint(Math::Vector4f *out);                           // 0x00A62FF0
    void ReleaseAnimController();                                                   // 0x00A630C0
    unsigned char IsMoving();                                                       // 0x00A630E0
    float StepLength(int ms);                                                       // 0x00A63100
    float GetSpeed();                                                               // 0x00A63120
    void SetCombatSpeed(bool combat);                                               // 0x00A631D0
    bool OnAnimEvent(AnimEvent *event);                                             // 0x00A631F0
    void AdoptAlternatePath();                                                      // 0x00A63210
    void CreateAlternatePath();                                                     // 0x00A63240
    void SelectPrimaryPath();                                                       // 0x00A632C0
    float SlopeFactor(float speed, float *dir);                                     // 0x00A63450
    void PushAnimInput(MoveUpdateFrame *update);                                    // 0x00A63520
    void UpdateSpeed(int dt, float dist);                                           // 0x00A635D0
    float StopClipTravelLeft();                                                     // 0x00A636B0
    Math::Vector4f *DirectionToTarget(Math::Vector4f *out, MoveUpdateFrame *input); // 0x00A63770
    void SetState(int state);                                                       // 0x00A63800
    void SetDesiredFacing(float *dir);                                              // 0x00A638B0
    void SetMoving(bool moving);                                                    // 0x00A639C0
    void CreateAnimController(MoveUpdateFrame *update, AnimBase *anim,
                              unsigned char gender);   // 0x00A639F0
    void RequestStop();                                // 0x00A63AC0
    void HardStop();                                   // 0x00A63AF0
    void TurnTowardMovement(MoveUpdateFrame *frame);   // 0x00A63B20
    void UpdateAnimController(MoveUpdateFrame *frame); // 0x00A63CE0
    void SetAppearanceType(unsigned short appearanceType,
                           unsigned char gender); // 0x00A63D10
    void StepPosition(MoveUpdateFrame *frame);    // 0x00A63D50
    bool AdvanceWaypoint();                       // 0x00A63E10
    float DistanceToEnd(MoveUpdateFrame *frame);  // 0x00A63E80
    bool AdvanceAlongPath(CCArea *area, float step, Math::Vector4f *pos,
                          Math::Vector4f *dir); // 0x00A63F40
    void FollowPath(MoveUpdateFrame *frame);    // 0x00A64350
    bool Update(MoveUpdateFrame *update);       // 0x00A644E0

    MovementPath *path;                          // +0x10
    MovementPath *primaryPath;                   // +0x14
    MovementPath *alternatePath;                 // +0x18
    bool alternateInUse;                         // +0x1C
    MovementParameters parameters;               // +0x20 (0x50 bytes)
    MovementAnimController *animationController; // +0x70
    bool visible;                                // +0x74
    bool enabled;                                // +0x75
    bool stateNotIdle;                           // +0x76
    Pathfinding::Vector4f movementDirection;     // +0x80
    Pathfinding::Vector4f desiredFacing;         // +0x90
    Pathfinding::Vector4f facing;                // +0xA0
    Pathfinding::Vector4f groundNormal;          // +0xB0
    Vector3 moveTargetPoint;                     // +0xC0
    char pad_CC[0xD0 - 0xCC];
    int moveTargetId;              // +0xD0
    float speedMultiplier;         // +0xD4
    float slopeFactor;             // +0xD8
    float speedOffset;             // +0xDC
    float speed;                   // +0xE0
    float targetSpeed;             // +0xE4
    float distanceLeft;            // +0xE8
    unsigned short appearanceType; // +0xEC
    int state;                     // +0xF0
    bool driven;                   // +0xF4
    bool suppressRun;              // +0xF5
    bool isRunning;                // +0xF6
    bool aimAtStrikePoint;         // +0xF7
    bool hasMoveTarget;            // +0xF8
    bool combatSpeed;              // +0xF9
};
