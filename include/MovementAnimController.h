#pragma once
#include "InclineController.h"
#include "CRules.h"
#include "dao_vc8_intrin.h"
#include <math.h>
#include <xmmintrin.h>

namespace std {
class wstring {
public:
    int unk0;
    union { wchar_t* buffer; int local[4]; } storage;
    unsigned size, capacity;
    wstring();
    wstring(const wchar_t*);
    ~wstring();
    wstring operator+(const wchar_t*) const;
    void FUN_004C3F90(unsigned n);
    void append(const wchar_t*);
};
}
namespace ECBase {
class ECString : public std::wstring {
public:
    bool operator==(const wchar_t* text);
};
template<class T> class ECDynArray {
public:
    int pad0;
    T* volatile first;
    T* last;
    int size() const { T* f = first; if (f == 0) return 0; return (int)(last - f); }
    T* at(unsigned i) { T* f = first; if (f == 0 || i >= (unsigned)(last - f)) return &s_default; return first + i; }
    static T s_default;
};
}
namespace Math { struct Vector4f { volatile float x, y; float z, w; }; }
struct Vector3 {
    float x, y, z;
    static float AngleBetween(const Vector3*, const Vector3*);
    static Vector3* Cross(Vector3*, const Vector3*, const Vector3*);
    static float Magnitude(const Vector3&);
};
class Quaternion {
public:
    float x, y, z, w;
    static float Yaw(Quaternion*);
};
class RootMotion {
public:
    char pad0[0x34];
    float translationScale;
    char pad38[8];
    void Reset();
    void SetYawScale(float);
};
struct TransitionState { char pad0[0xc]; unsigned id; };
class AnimClip {
public:
    char pad0[0x20];
    union { Vector3 endTranslation; struct { float x, y, z; }; };
    int GetLengthMs();
    bool GetGobRotation(int, Quaternion*);
    bool GetGobTranslation(int, Vector3*);
};
class LeanController {
public:
    virtual ~LeanController();
    LeanController();
    char pad04[0x20-4];
    float leanValue;
    char pad24[0xc];
    void Reset();
    float Update(unsigned, void*);
    float Decay(unsigned);
};
class AnimBase {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual bool PlayAnimationById(unsigned, float, float, float, float, void*, bool);
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void PlayLeafClipNames(const ECBase::ECDynArray<ECBase::ECString>*, float, float);
    virtual void StopLeafClipNames(const ECBase::ECDynArray<ECBase::ECString>*);
    virtual void SetSpeed(const void*, float, int);
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void SetBlendCurve(void*, void*, bool, void*);
    virtual void SetWeight(const std::wstring*, float, float, int);
    char pad04[0x80-4];
    RootMotion root;
    TransitionState* transition;
    char padC4[0x13c-0xc4];
    int unk13C;
    union { unsigned nextAnimId; int unk140; };
    void* GetClipRootTreeName(int);
    void* FindTreeNameForClip(void*);
    float GetWeightById(int, void*);
    float GetWeight(void*, void*);
    bool SetWeightById(unsigned, float, float, void*);
    bool SetBlendCurveById(unsigned, void*, int, void*);
    void SetRootWeightById(int, float, float);
    void SetRootBlendCurveById(int, void*, bool);
    void* FindBlendCurve(int, int, void*, void*);
    void SetCurrentAnimation(int, float, float, float, void*, void*, bool);
    bool HasAnimationById(unsigned, void*);
    AnimClip* GetNodeById(int);
    int GetAnimationTimeById(int);
    void SwapTreesIfOutOfOrder(std::wstring*, std::wstring*);
};
struct MovementInput { __m128 vecs[5]; float remainingDistance, speed, targetSpeed; };
struct AnimEvent { int type; int unk04[5]; const wchar_t* name; const wchar_t* value; };
class MovementAnimController {
public:
    virtual ~MovementAnimController();
    struct Data {
        AnimBase* animBase;
        LeanController* lean;
        InclineController* incline;
        unsigned short appearanceRow;
        float animSpeeds[4];
        float gameSpeeds[3];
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
        Math::Vector4f previousInput[5];
        float previousRemainingDistance;
        float previousSpeed;
        float previousTargetSpeed;
        int previousState;
        Math::Vector4f input[5];
        float remainingDistance;
        float speed;
        float targetSpeed;
        int state;

        __forceinline Data(AnimBase* p) : animBase(p), lean(0), incline(0), appearanceRow(0) {
            ((volatile float&)animSpeeds[0]) = 1.0f;
            ((volatile float&)animSpeeds[1]) = 1.0f;
            ((volatile float&)animSpeeds[2]) = 1.0f;
            ((volatile float&)animSpeeds[3]) = 1.0f;
            ((volatile float&)gameSpeeds[0]) = 1.0f;
            ((volatile float&)gameSpeeds[1]) = 1.0f;
            ((volatile float&)gameSpeeds[2]) = 1.0f;
            ((volatile unsigned int&)moveFlags) = 0;
            ((volatile float&)playRateMultiplier) = 1.0f;
            ((volatile unsigned int&)previousMoveFlags) = 0;
            ((volatile int&)mode) = 1;
            ((volatile float&)straightShare) = 0.0f;
            ((volatile int&)motionClass) = 0;
            ((volatile int&)transitionClip) = 0;
            ((volatile float&)blend) = -1.0f;
            ((volatile int&)nextStopClip) = 0;
            ((volatile bool&)combat) = false;
            ((volatile bool&)leafClipsRunning) = false;
            ((volatile float&)leafStartOffset) = 0.0f;
            ((volatile bool&)locked) = false;
            ((volatile float&)appliedPlayRate) = 0.0f;
            ((volatile bool&)strafing) = false;
            ((volatile bool&)active) = false;
            previousInput[0].x = 0.0f;
            previousInput[0].y = 0.0f;
            previousInput[0].z = 0.0f;
            previousInput[1].x = 0.0f;
            previousInput[1].y = 0.0f;
            previousInput[1].z = 0.0f;
            previousInput[2].x = 0.0f;
            previousInput[2].y = 0.0f;
            previousInput[2].z = 0.0f;
            previousInput[3].x = 0.0f;
            previousInput[3].y = 0.0f;
            previousInput[3].z = 0.0f;
            previousInput[4].x = 0.0f;
            previousInput[4].y = 0.0f;
            previousInput[4].z = 1.0f;
            ((volatile int&)previousState) = 0;
            previousRemainingDistance = 0.0f;
            previousSpeed = 0.0f;
            previousTargetSpeed = 0.0f;
            input[0].x = 0.0f;
            input[0].y = 0.0f;
            input[0].z = 0.0f;
            input[1].x = 0.0f;
            input[1].y = 0.0f;
            input[1].z = 0.0f;
            input[2].x = 0.0f;
            input[2].y = 0.0f;
            input[2].z = 0.0f;
            input[3].x = 0.0f;
            input[3].y = 0.0f;
            input[3].z = 0.0f;
            input[4].x = 0.0f;
            input[4].y = 0.0f;
            input[4].z = 1.0f;
            ((volatile int&)state) = 0;
            remainingDistance = 0.0f;
            speed = 0.0f;
            targetSpeed = 0.0f;
        }
    };

    char pad04[0xc];
    Data data;
    std::wstring movementTreeName;
    std::wstring combatTreeName;
    std::wstring* currentTreeName;
    char pad17C[4];
    static ECBase::ECDynArray<ECBase::ECString> s_leafNamesCombat, s_leafNamesNonCombat;
    static char s_startStopEnabled;
    static std::wstring s_paramMotion, s_paramTransition, s_paramWalk, s_paramRun, s_paramWalkBackward, s_paramWalkForward;
    static std::wstring s_nameRunLeanRight, s_nameRunLeanLeft, s_nameWalkForward, s_nameWalkBackward, s_nameRunForward;
    static std::wstring s_nameWalkForwardLeft, s_nameWalkForwardRight, s_nameWalkBackwardLeft, s_nameWalkBackwardRight;
    MovementAnimController(AnimBase*);
    bool IsBackward() const { return ((data.moveFlags >> 1) & 1) != 0; }
    bool IsLeft() const { return ((data.moveFlags >> 4) & 1) != 0; }
    bool IsRight() const { return ((data.moveFlags >> 5) & 1) != 0; }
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
    float ComputeRunLean(int dtMs, void* heading, float speed);
    float ComputePlayRate(float speed);
    void EnterIdle();
    float StopTriggerGuard();
    void EnterStop();
    void EnterStart();
    void EnterTurnInPlace();
    void SetInput(const MovementInput* in);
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
    bool OnAnimEvent(AnimEvent* event);
};

// Preserve the inline character buffer's /GS classification at event-handler call sites.
// The shared string declaration otherwise uses opaque words for its small buffer.
template<class T> class LocalStringStorage {
    wchar_t storage[sizeof(T) / sizeof(wchar_t)];
public:
    __forceinline LocalStringStorage(const wchar_t* text) {
        ((std::wstring*)storage)->std::wstring::wstring(text);
    }
    __forceinline ~LocalStringStorage() {
        ((std::wstring*)storage)->std::wstring::~wstring();
    }
    __forceinline operator const std::wstring&() const { return *(const std::wstring*)storage; }
    __forceinline T* operator->() { return (T*)storage; }
};
