#pragma once
// LookAt, 0x170 bytes: a creature's look-at state. CCCreature::GetLookAt
// 0x0069E9D0 allocates it (0x0069E9FD push 0x170 before 0x0069EA02 call
// 0x00413660 (operator new)) and builds it with the constructor 0x006CA690. No
// RTTI, no virtual functions. LookAt is one class, not a namespace: it has a
// constructor and members that take this, and static data (s_partConfigs ...).
// Its nested types, the library's LookAt::AimInfo (defined in
// include/LookAt/AimInfo.h as `class LookAt::AimInfo`) and LookAt::PartConfig
// (defined here: the static array s_partConfigs needs it complete), are
// declared here. PartLookAtController is not nested: its RTTI name is the
// global PartLookAtController, so it stays a global class
// (include/PartLookAtController.h), whose settings pointer is typed void*
// because LookAt must hold three of them by value (their complete type) before
// LookAt::PartConfig can be named. Every offset: structs.csv rows for LookAt,
// each with its exe witness.
#include <new>
#include <string.h>
#include "PartLookAtController.h"
#include "Quaternion.h"
#include "Math/Vector4f.h"

class AnimBase;
class CCCreature;
class CCObject;
class C2DASource;

class LookAt;
__forceinline void *operator new(size_t, LookAt *location)
{
    return location;
}

class LookAt
{
  public:
    class AimInfo; // include/LookAt/AimInfo.h
    // one of the three look_at.gda rows (0x34 bytes each: GetPartConfig
    // 0x007F6350 imul eax,eax,0x34; EnsureConfigsLoaded 0x007F632C add edi,0x34)
    class PartConfig
    {
      public:
        PartConfig()
        {
            memset(this, 0, sizeof(*this));
        }
        void Load(C2DASource *gdaTable, unsigned int rowId); // 0x007F5C40
        int centreRow;                                       // +0x0
        int upRow;                                           // +0x4
        int downRow;                                         // +0x8
        float minAnimYaw;                                    // +0xC
        float maxAnimYaw;                                    // +0x10
        float minAnimPitch;                                  // +0x14
        float maxAnimPitch;                                  // +0x18
        float maxAllowedYaw;                                 // +0x1C
        float maxAllowedPitch;                               // +0x20
        float minSpeed;                                      // +0x24
        float maxSpeed;                                      // +0x28
        float slowCos;                                       // +0x2C
        float fastCos;                                       // +0x30
    };

    LookAt(CCCreature *creature); // 0x006CA690 (the creature; LookAt_FromModel
                                  // 0x006CA800 is the overload for a model)
    LookAt(AnimBase *model);      // 0x006CA800
    __forceinline LookAt *LookAt_FromModel(void *model)
    {
        return ::new (this) LookAt(static_cast<AnimBase *>(model));
    }
    void Disable();                                // 0x006C9E60
    void StartPartClips();                         // 0x006C9EF0
    void SetTurnSpeedMultiplier(float multiplier); // 0x006C9F10
    void InitState();                              // 0x006C9F80
    void SetNeutralOffset(float yaw, float pitch); // 0x006C9FE0
    void SetEyePlacement(const Math::Vector4f *eyePosition, const Quaternion *rotation,
                         const Quaternion *offset);                                                          // 0x006CA040
    void SetTargetPosition(unsigned char hasTarget, const Math::Vector4f *position);                             // 0x006CA100
    void ClearEyeOffsetRotation();                                                               // 0x006CA130
    void ApplyPart(PartLookAtController *p, unsigned char flag, float dt, Quaternion *q, bool force); // 0x006CA150
    void RecomputeTargetRotation();                                                              // 0x006CA250
    static bool __cdecl GetModelEyePlacement(LookAt *cfg, void *model, Math::Vector4f *outPos, Quaternion *outRot,
                                             Quaternion *outUp,
                                             AimInfo *aimInfo); // 0x006CA450 (cfg: GetModelEyePlacementThiscall passes
                                                                // this)
    void SetTargetSlot(int objectId, int slot);                 // 0x006CA950
    void Apply(float dt, bool force);                           // 0x006CA990
    unsigned char GetModelEyePlacementThiscall(void *model, Math::Vector4f *outPos, Quaternion *outRot, Quaternion *outUp, AimInfo *aimInfo); // 0x006CAAD0
    void Enable();                                                                                // 0x006CAB00
    void ResetToNeutralNoRestart();                                                               // 0x006CAB40
    void ResetToNeutral();                                                                        // 0x006CAB90
    void GetObjectEyePlacement(CCObject *object, Math::Vector4f *outPos, Quaternion *outRot, Quaternion *outUp,
                               AimInfo *aimInfo);           // 0x006CABF0
    unsigned int FillAttackTargetSlot(AimInfo *aimInfo); // 0x006CACD0
    void Update(float dt);                               // 0x006CAD80
    static void __cdecl ApplyDegreeTuning();             // 0x007F5FB0
    static void __cdecl ComputeLimitsInDegrees();        // 0x007F6170
    static void __cdecl EnsureConfigsLoaded();           // 0x007F62F0
    static PartConfig *__cdecl GetPartConfig(int row);   // 0x007F6350

    static PartConfig s_partConfigs[3];         // 0x00C390E8..0x00C39184, library:
                                                // LookAt::s_partConfigs
    static unsigned char s_configsLoaded;       // set by EnsureConfigsLoaded 0x007F62F0
                                                // (library: LookAt::s_configsLoaded)
    static unsigned char s_degreeTuningEnabled; // library: LookAt::s_degreeTuningEnabled
    static float s_limitsRadians[18];           // 0x48 bytes, library: LookAt::s_limitsRadians
    static Quaternion s_modelEyeRotation;       // library: LookAt::s_modelEyeRotation

    CCCreature *owner;                   // +0x00 0x006CA6C0 mov [esi],eax in the constructor
    AnimBase *model;                     // +0x04 0x006CA836 in LookAt_FromModel
    unsigned char followEyes;            // +0x08 InitState 0x006C9FA8 (1)
    unsigned char followHead;            // +0x09 (1)
    unsigned char followBody;            // +0x0A (0)
    unsigned char shotFollowEyes;        // +0x0B (1)
    unsigned char shotFollowHead;        // +0x0C (1)
    unsigned char shotFollowBody;        // +0x0D (0)
    unsigned char shotLoaded;            // +0x0E
    char pad_000F[1];                    // +0x0F nothing proves a field here
    PartLookAtController eyesController; // +0x10 0x006CA6E1 call 0x007F5BC0 with
                                         // ecx = esi+0x10 (part config 0)
    PartLookAtController headController; // +0x54 0x006CA703 (part config 1)
    PartLookAtController bodyController; // +0x98 Apply 0x006CAA04 lea
                                         // edx,[esi+0x98] (part config 2)
    int state;                           // +0xDC InitState 0x006C9F8D (0)
    Math::Vector4f eyePosition;          // +0xE0 SetEyePlacement 0x006CA056 movaps [esi+0xe0],xmm0
    Quaternion eyeOrientation;           // +0xF0 SetEyePlacement 0x006CA0CB
    Quaternion eyeRotation;              // +0x100 0x006CA066
    Quaternion eyeOffsetRotation;        // +0x110 0x006CA090
    Math::Vector4f targetPosition;       // +0x120 SetTargetPosition 0x006CA119 movaps
                                         // [ecx+0x120],xmm0
    unsigned char hasTarget;             // +0x130 0x006CA109
    char pad_0131[3];                    // +0x131
    Quaternion neutralOffset;            // +0x134 SetNeutralOffset 0x006CA00A
    unsigned char dirty;                 // +0x144 InitState 0x006C9FBA (1)
    char pad_0145[3];                    // +0x145
    int glanceCountdownMs;               // +0x148 Update 0x006CAF3A
    int targetSlots[4];                  // +0x14C SetTargetSlot 0x006CA97C mov
                                         // [esi+edx*4+0x14c],ecx
    Quaternion targetRotation;           // +0x15C RecomputeTargetRotation 0x006CA2ED
    unsigned char enabled;               // +0x16C InitState 0x006C9FB4 (1)
    unsigned char keepEyeOffsetRotation; // +0x16D Update 0x006CAE3A
    char pad_016E[2];                    // +0x16E
};
