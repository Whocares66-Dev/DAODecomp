#pragma once

#include "AnimBase.h"
#include "AnimEvent.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "InclineController.h"
#include "LeanController.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "Pathfinding/Vector4f.h"

struct MovementInput
{
    Pathfinding::Vector4f position, movementDirection, desiredFacing, facing, groundNormal; // assigned with bare movaps
    float remainingDistance, speed, targetSpeed;
    int state; // +0x5C, zeroed by MovementController::PushAnimInput
};

class MovementAnimController
{
  public:
    virtual ~MovementAnimController();
    enum Mode
    {
        IdleMode = 1,
        MotionMode = 2,
        StartMode = 4,
        StopMode = 8,
        TurnMode = 0x10
    };
    struct Data
    {
        AnimBase *animBase;
        LeanController *lean;
        InclineController *incline;
        unsigned short appearanceRow;
        // Reset as a whole: LoadAppearance 0x00A6B2B0 builds a default one and assigns it (a 28-byte rep movsd).
        struct Speeds
        {
            float animSpeeds[4];
            float gameSpeeds[3];
            Speeds()
            {
                for (int i = 0; i < 4; ++i)
                    animSpeeds[i] = 1.0f;
                for (int i = 0; i < 3; ++i)
                    gameSpeeds[i] = 1.0f;
            }
        } speeds; // +0x20
        int pad3C;
        unsigned int moveFlags;
        unsigned int previousMoveFlags;
        float playRateMultiplier;
        float straightShare;
        float blend;
        int mode;
        int motionClass;
        int transitionClip;
        int nextStopClip;
        float leafStartOffset;
        float appliedPlayRate;
        bool combat;
        bool leafClipsRunning;
        bool locked;
        bool strafing;
        bool active;
        MovementInput previousInput; // +0x80
        MovementInput input;         // +0xE0

        static Math::Vector4f &ClearXY(Math::Vector4f &v)
        {
            v.x = 0.0f;
            v.y = 0.0f;
            return v;
        }

        __forceinline Data(AnimBase *p) : animBase(p), lean(0), incline(0), appearanceRow(0)
        {
            moveFlags = 0;
            playRateMultiplier = 1.0f;
            previousMoveFlags = 0;
            mode = IdleMode;
            straightShare = 0.0f;
            motionClass = 0;
            transitionClip = 0;
            blend = -1.0f;
            nextStopClip = 0;
            combat = false;
            leafClipsRunning = false;
            leafStartOffset = 0.0f;
            locked = false;
            appliedPlayRate = 0.0f;
            strafing = false;
            active = false;
            ClearXY(previousInput.position).z = 0.0f;
            ClearXY(previousInput.movementDirection).z = 0.0f;
            ClearXY(previousInput.desiredFacing).z = 0.0f;
            ClearXY(previousInput.facing).z = 0.0f;
            ClearXY(previousInput.groundNormal).z = 1.0f;
            previousInput.state = 0;
            previousInput.remainingDistance = 0.0f;
            previousInput.speed = 0.0f;
            previousInput.targetSpeed = 0.0f;
            ClearXY(input.position).z = 0.0f;
            ClearXY(input.movementDirection).z = 0.0f;
            ClearXY(input.desiredFacing).z = 0.0f;
            ClearXY(input.facing).z = 0.0f;
            ClearXY(input.groundNormal).z = 1.0f;
            input.state = 0;
            input.remainingDistance = 0.0f;
            input.speed = 0.0f;
            input.targetSpeed = 0.0f;
        }
    };

    // Animation table 0 (anim_base.gda), keyed by ID in GdaTables::LoadAnimNames.
    enum MovementAnimId
    {
        NoAnimation = 0,
        Pause = 1,
        WalkDescend = 52,
        WalkBackwardRight = 53,
        WalkBackwardLeft = 54,
        WalkBackward = 55,
        WalkForward = 56,
        WalkAscend = 57,
        TurnRight90 = 59,
        TurnLeft90 = 61,
        RunLeanRight = 65,
        RunLeanLeft = 66,
        RunForward = 70,
        RunAscend = 71,
        RunDescend = 72,
        WalkForwardRight = 78,
        WalkForwardLeft = 79,
        PauseRunForward = 84,
        PauseWalkForward = 85,
        PauseWalkBackward = 86,
        PauseTurnRight180RunForward = 87,
        PauseTurnLeft180RunForward = 88,
        PauseTurnRight180WalkForward = 89,
        PauseTurnLeft180WalkForward = 90,
        PauseTurnRight90RunForward = 91,
        PauseTurnLeft90RunForward = 92,
        PauseTurnRight90WalkForward = 93,
        PauseTurnLeft90WalkForward = 94
    };

    Data data;
    ECBase::ECString movementTreeName;
    ECBase::ECString combatTreeName;
    ECBase::ECString *currentTreeName;
    static ECBase::ECDynArray<ECBase::ECString> s_leafNamesCombat, s_leafNamesNonCombat;
    // animation ids OnAnimEvent tests an event against (0x00C4C89C, 0x00C4C8AC)
    static ECBase::ECDynArray<MovementAnimId> s_runAnimIds, s_walkAnimIds;
    static char s_startStopEnabled;
    static ECBase::ECString s_paramMotion, s_paramTransition, s_paramWalk, s_paramRun, s_paramWalkBackward,
        s_paramWalkForward;
    static ECBase::ECString s_nameRunLeanRight, s_nameRunLeanLeft, s_nameWalkForward, s_nameWalkBackward,
        s_nameRunForward;
    static ECBase::ECString s_nameWalkForwardLeft, s_nameWalkForwardRight, s_nameWalkBackwardLeft,
        s_nameWalkBackwardRight;
    MovementAnimController(AnimBase *animBase);
    bool IsBackward() const
    {
        return ((data.moveFlags >> 1) & 1) != 0;
    }
    bool IsLeft() const
    {
        return ((data.moveFlags >> 4) & 1) != 0;
    }
    bool IsRight() const
    {
        return ((data.moveFlags >> 5) & 1) != 0;
    }
    void StopLeafClips();
    void StartLeafClips(unsigned int offset);
    float ComputeRunBlend(float speed);
    int GetTransitionClipId(char forceNextStop);
    void SetRunLeanWeights(float leanValue, float blend);
    bool IsRunSpeed(float speed) const;
    void SetState(int state);
    void ActivateTree();
    void ZeroTreeWeights();
    void DeactivateWhenFaded();
    void ApplyModeWeights();
    unsigned int ComputeMoveFlags(int dt);
    void ClearTransition();
    void PlayTransition(unsigned int clipId, float speed);
    void ComputeMotionClass();
    void OnEnterMotionMode(int oldMode, unsigned int offset);
    float ComputeRunLean(int dtMs, const Math::Vector4f *heading, float speed);
    float ComputePlayRate(float speed);
    void EnterIdle();
    float StopTriggerGuard();
    void EnterStop();
    void EnterStart();
    void EnterTurnInPlace();
    void SetInput(const MovementInput *in);
    void LoadAppearance(unsigned short appearanceRow, char gender);
    void UpdatePlayRate();
    void OnEnterIdleMode(int oldMode);
    void OnEnterStartMode(int oldMode);
    void OnEnterStopMode(int oldMode);
    void OnEnterTurnMode(int oldMode);
    void UpdateMotionWeights(int dt);
    void UpdateStrafeWeights(int dt);
    void SetMode(int mode, unsigned int offset);
    void UpdateNoMotion();
    void UpdateMotion(int dt);
    void HardStop();
    void SetCombat(bool combat);
    void Update(int dt);
    void EndTransition();
    bool OnAnimEvent(AnimEvent *event);
};
