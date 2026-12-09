#pragma once
#include "InclineController.h"
#include "CRules.h"
#include "dao_vc8_intrin.h"
#include <math.h>
#include <xmmintrin.h>

#include <string>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "RootMotion.h"
#include "AnimBase.h"
#include "LeanController.h"
struct MovementInput
{
    __m128 vecs[5];
    float remainingDistance, speed, targetSpeed;
};
#include "AnimEvent.h"
namespace Math { class Vector4f; }
class MovementAnimController
{
  public:
    virtual ~MovementAnimController();
    struct Data
    {
        struct InputVector
        {
            float x, y;
            float z, w;
            // Only Data's constructor calls it. Stand-in: with plain x and y stores VC8 schedules
            // MovementAnimController's vftable store after the first loads (0x00A69EC0, 7..12 bytes).
            void Set(float x_, float y_, float z_)
            {
                volatile InputVector &v = *this;
                v.x = x_;
                v.y = y_;
                z = z_;
            }
        };
        AnimBase *animBase;
        LeanController *lean;
        InclineController *incline;
        unsigned short appearanceRow;
        // Reset as a whole: LoadAppearance 0x00A6B2B0 builds a default one and assigns it (a 28-byte rep movsd).
        struct Speeds
        {
            float animSpeeds[4];
            float gameSpeeds[3];
            __forceinline Speeds()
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
        char pad1[0x80 - 0x71];
        InputVector previousInput[5];
        float previousRemainingDistance;
        float previousSpeed;
        float previousTargetSpeed;
        int previousState;
        InputVector input[5];
        float remainingDistance;
        float speed;
        float targetSpeed;
        int state;

        // The speed arrays are filled by Speeds' loops and the input vectors by Set: each its own store group, so VC8
        // keeps the member stores in this order (direct member stores alone are interleaved by the scheduler).
        __forceinline Data(AnimBase *p) : animBase(p), lean(0), incline(0), appearanceRow(0)
        {
            moveFlags = 0;
            playRateMultiplier = 1.0f;
            previousMoveFlags = 0;
            mode = 1;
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
            previousInput[0].Set(0.0f, 0.0f, 0.0f);
            previousInput[1].Set(0.0f, 0.0f, 0.0f);
            previousInput[2].Set(0.0f, 0.0f, 0.0f);
            previousInput[3].Set(0.0f, 0.0f, 0.0f);
            previousInput[4].Set(0.0f, 0.0f, 1.0f);
            previousState = 0;
            previousRemainingDistance = 0.0f;
            previousSpeed = 0.0f;
            previousTargetSpeed = 0.0f;
            input[0].Set(0.0f, 0.0f, 0.0f);
            input[1].Set(0.0f, 0.0f, 0.0f);
            input[2].Set(0.0f, 0.0f, 0.0f);
            input[3].Set(0.0f, 0.0f, 0.0f);
            input[4].Set(0.0f, 0.0f, 1.0f);
            state = 0;
            remainingDistance = 0.0f;
            speed = 0.0f;
            targetSpeed = 0.0f;
        }
    };

    enum MovementAnimId
    {
        MOVEMENT_ANIM_NONE = 0
    };

    char pad04[0xc];
    Data data;
    ECBase::ECString movementTreeName;
    ECBase::ECString combatTreeName;
    ECBase::ECString *currentTreeName;
    char pad17C[4];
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
    MovementAnimController(AnimBase *);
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
    int GetTransitionClipId(char param_1);
    void SetRunLeanWeights(float leanValue, float blend);
    bool IsRunSpeed(float speed) const;
    void SetState(int state);
    void ActivateTree();
    void ZeroTreeWeights();
    void DeactivateWhenFaded();
    void ApplyModeWeights();
    unsigned int ComputeMoveFlags(int dt);
    void ClearTransition();
    void PlayTransition(unsigned int param_1, float param_2);
    void ComputeMotionClass();
    void OnEnterMotionMode(int oldMode, unsigned int offset);
    float ComputeRunLean(int dtMs, void *heading, float speed);
    float ComputePlayRate(float speed);
    void EnterIdle();
    float StopTriggerGuard();
    void EnterStop();
    void EnterStart();
    void EnterTurnInPlace();
    void SetInput(const MovementInput *in);
    void LoadAppearance(unsigned short param, char param2);
    void UpdatePlayRate();
    void OnEnterIdleMode(int oldMode);
    void OnEnterStartMode(int param);
    void OnEnterStopMode(int param);
    void OnEnterTurnMode(int mode);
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

// Preserve the inline character buffer's /GS classification at event-handler
// call sites. The shared string declaration otherwise uses opaque words for its
// small buffer.
template <class T> class LocalStringStorage
{
    wchar_t storage[sizeof(T) / sizeof(wchar_t)];

  public:
    __forceinline LocalStringStorage(const wchar_t *text)
    {
        ((ECBase::ECString *)storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ~LocalStringStorage()
    {
        ((ECBase::ECString *)storage)->ECBase::ECString::~ECString();
    }
    __forceinline operator const ECBase::ECString &() const
    {
        return *(const ECBase::ECString *)storage;
    }
    __forceinline T *operator->()
    {
        return (T *)storage;
    }
};
