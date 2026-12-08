#pragma once
// A projectile in flight: a client object (RTTI: CProjectile : CCObject :
// CGameObject, SmartData::SmartObject, SEffectsHolder), 0x510 bytes (0x00679691
// push 0x510 before operator new in CProjectileManager::NewProjectile
// 0x00679670). vftable 0x00B23BB4, 114 slots: CCObject's 112 with slots 0
// (destructor), 8, 86 and 87 overridden, then two of its own (112, 113). Fields
// from structs.csv, each with the instruction that reaches it.
#include "CCObject.h"
#include "AttackRecordList.h"
#include "ECBase/ECDynArray.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "World.h"
#include <vector>
#include <stddef.h>

class CCArea;
class CScriptEvent;
class SoundEventInstance;
namespace GraphicsStructures
{
class ObjectNode;
}

class CProjectile : public CCObject
{
  public:
    CProjectile();             // 0x007E8410
    virtual ~CProjectile();    // slot 0: 0x007E8600 (scalar deleting 0x007E89D0)
    virtual CProjectile *AsProjectile() // CGameObject slot 8: Stub::ReturnThis 0x0079AF30
    {
        return this;
    }
    virtual void RestoreState(); // slot 86: folded with Stub::NoOp 0x005BDCF0
    // slot 112 is declared before the Update overrides: VC8 gives a new overload
    // the slot after its name's first declaration in the class
    virtual int vf1C0(int, int);   // slot 112, new: folded with Stub::ReturnZero_8 0x00A21F90
    virtual void Update();         // slot 87: folded with Stub::NoOp 0x005BDCF0
    virtual void Update(float dt); // slot 113, new: 0x007E9630

    void PlaySurfaceHitSound(World::RaycastHit *hit);   // 0x007E67F0
    void MarkForRemoval();                 // 0x007E6850
    void StopAttachedEffect();             // 0x007E6860
    bool SetModelRotation(Quaternion *rotation); // 0x007E6880
    AttackRecord *GetAttackRecord();       // 0x007E68A0: records.Get(0)
    CastRecord *GetCastRecord();           // 0x007E68B0: add ecx,0x488; jmp 0x006972A0 (the
                                           // records' cast record)
    bool AddModelToArea(CCArea *area);     // 0x007E69B0
    bool IsInsideCasterSpace();            // 0x007E6A10
    Math::Vector4f ComputeStuckPosition(const Math::Vector4f &hitPoint); // 0x007E6A80
    void BeginCessation();                                               // 0x007E6B40
    void UpdateImpactTimer(float dt);                                    // 0x007E6C60
    void UpdateCessation(float dt);                                      // 0x007E6CB0
    Quaternion *GetModelRotation(Quaternion *out);                       // 0x007E6D80
    GraphicsStructures::ObjectNode *GetCasterHoldNode();                 // 0x007E6DA0
    Math::Vector4f *GetSourcePosition(Math::Vector4f *out);              // 0x007E6EA0
    GraphicsStructures::ObjectNode *GetTargetHookNode();                 // 0x007E6F00
    void AttachToHoldNode();                                             // 0x007E6F70
    void DetachFromTarget();                                             // 0x007E70E0
    Math::Vector4f *GetDestination(Math::Vector4f *out);                 // 0x007E7120
    void QueueAbilityCastImpact(CGameObject *receiver,
                                ECBase::ECDynArray<unsigned int> *hitObjects); // 0x007E71C0
    bool LoadModel();                                                          // 0x007E7390
    void ReleaseModelAndEffects();                                             // 0x007E7680
    void ScatterMissAim();                                                     // 0x007E76D0
    void StickInTarget(CCObject *hitObject);                                   // 0x007E79D0
    float ComputeLaunchAngle();                                                // 0x007E7CF0
    Quaternion GetLaunchRotation();                                            // 0x007E7F20
    // 0x007E7FC0 (ret 4): when no VFX is attached, the animation's current model
    // collects its weapon-trail nodes (kind 0x15) into the function-static
    // s_trailObjects 0x00C38F14 and each one's on-byte +0x1C0 is set
    void SetWeaponTrailsActive(bool active);
    void Launch();            // 0x007E80E0
    void Start(CCArea *area); // 0x007E8700
    void RaiseAttackImpact(CGameObject *object,
                           ECBase::ECDynArray<unsigned int> *hitIds); // 0x007E87C0
    void RaiseImpact(ECBase::ECDynArray<unsigned int> *hitIds);       // 0x007E89F0
    bool SweepCollision(Math::Vector4f *outHitPoint, unsigned int *outHitObject, Math::Vector4f *from,
                        Math::Vector4f *to); // 0x007E8C10
    void Arrive(Math::Vector4f *position);             // 0x007E90B0
    void UpdateFlying(float step);           // 0x007E9170

    static Vector3f s_gravity; // 0x00C11840 (16-aligned)
    static const wchar_t *s_spawnHookNodeName;
    static const wchar_t *s_impactHookNodeName;

    bool launched;      // +0x440 0x007E83C7
    bool stuckInTarget; // +0x441 0x007E7CC6
    char pad442[2];
    int life;  // +0x444 0x007E8747 (1 started, 2 to be removed)
    int state; // +0x448 0x007E964B (1 held, 2 flying, 3 arrived, 4 ceasing)
    char pad44C[4];
    Math::Vector4f velocity;                          // +0x450 0x007E82F3
    float mass;                                       // +0x460 0x007E8128
    float initialSpeed;                               // +0x464 0x007E814E
    float distanceFlown;                              // +0x468 0x007E9516
    float modelLength;                                // +0x46C 0x007E7610
    float modelWidth;                                 // +0x470 0x007E7633
    float arrivedSeconds;                             // +0x474 0x007E6C67
    float ceasingSeconds;                             // +0x478 0x007E6CB7
    float cessationLength;                            // +0x47C 0x007E6BDC
    int attachedVfxHandle;                            // +0x480 0x007E70A7
    SoundEventInstance *flyingSound;                  // +0x484 0x007E8376
    AttackRecordList records;                         // +0x488 0x007E848E
    ECBase::ECDynArray<unsigned int> reportedObjects; // +0x494 0x007E849F
    int projectileRow;                                // +0x4A4 0x006B70F7
    int targetHook;                                   // +0x4A8 0x00679B73
    int attachedVfxRow;                               // +0x4AC 0x006B7101
    int ammoBaseItem;                                 // +0x4B0 0x006B710B
    int casterHook;                                   // +0x4B4 0x007E8540
    bool fromAbility;                                 // +0x4B8 0x006B70E9
    bool wideAngle;                                   // +0x4B9 0x00661DD9
    bool usesAmmunition;                              // +0x4BA 0x006B7111
    char pad4BB;
    unsigned int casterId;      // +0x4BC 0x006B70C5
    unsigned int targetId;      // +0x4C0 0x006B7203
    unsigned int eventTargetId; // +0x4C4 0x00661DE3
    char pad4C8[8];
    Math::Vector4f sourcePosition;                  // +0x4D0 0x00661DA8
    Math::Vector4f destination;                     // +0x4E0 0x006B7209
    float holdOffset;                               // +0x4F0 0x006B70DD
    CScriptEvent *impactEvent;                      // +0x4F4 0x00661F15
    ECBase::ECDynArray<CScriptEvent *> onHitEvents; // +0x4F8 0x007E84D6
    char pad508[8];
};

typedef char CProjectile_launched_at_0x440[offsetof(CProjectile, launched) == 0x440 ? 1 : -1];
typedef char CProjectile_records_at_0x488[offsetof(CProjectile, records) == 0x488 ? 1 : -1];
typedef char CProjectile_projectileRow_at_0x4A4[offsetof(CProjectile, projectileRow) == 0x4A4 ? 1 : -1];
typedef char CProjectile_targetId_at_0x4C0[offsetof(CProjectile, targetId) == 0x4C0 ? 1 : -1];
typedef char CProjectile_sourcePosition_at_0x4D0[offsetof(CProjectile, sourcePosition) == 0x4D0 ? 1 : -1];
typedef char CProjectile_onHitEvents_at_0x4F8[offsetof(CProjectile, onHitEvents) == 0x4F8 ? 1 : -1];
typedef char CProjectile_size_0x510[sizeof(CProjectile) == 0x510 ? 1 : -1];
