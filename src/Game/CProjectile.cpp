// The original translation unit of the object 0x007E67F0..0x007E96B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "Graphics/IRenderableNode.h"
#include "AttackRecordList.h"
#include "AttackRecord.h"
#include "CProjectile.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CScriptEvent.h"
#include "Abilities.h"
#include "AIMaster.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeWeapontrail.h"
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "dao_vc8_intrin.h"
#include "CRules.h"
#include "ProjectileCache.h"
#include "SoundEventInstance.h"
#include "SoundManager.h"
#include "VfxManager.h"
#include "VisualEffectParams.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IBaseObject.h"
#include <math.h>
#include <new>
#include <stdlib.h>
#include <xmmintrin.h>

extern const float DAT_00B23A50;

// CProjectile tuning constants in .rdata (0x00B23A40..0x00B23A60; 0x00B23A50 = 0.75f is DAT_00B23A50 in
// GameConstants.cpp). External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kProjectileGravityZ = -9.81f;            // 0x00B23A40
extern const float DAT_00B23A44 = 0.2f;                     // 0x00B23A44 (ScatterMissAim::s_minScatterScale)
extern const float kProjectileScatterDistance = 10.0f;      // 0x00B23A48
extern const float DAT_00B23A4C = 0.01f;                    // 0x00B23A4C (UpdateFlying::s_arrivalDistance)
extern const float kProjectileMinModelWidth = 0.1f;         // 0x00B23A54
extern const float kProjectileHalfExtentScale = 0.5f;       // 0x00B23A58
extern const unsigned int kProjectileStaticMask = 0x1024;   // 0x00B23A5C
extern const unsigned int kProjectileDynamicMask = 0x20002; // 0x00B23A60

template __declspec(noinline) void std::vector<Graphics::IRenderableNode *>::resize(size_type newSize);

namespace
{
class ScopedVisualEffectParams : public VisualEffectParams
{
  public:
    __forceinline ScopedVisualEffectParams()
    {
        scale = 1.0f;
        tint = 0;
    }
    __forceinline ~ScopedVisualEffectParams()
    {
        ReleaseTint();
    }
};

} // namespace

struct __declspec(align(16)) Vector4Scratch
{
    Math::Vector4f value;
    Vector4Scratch()
    {
    }
};

struct ScatterMissScratch
{
    __declspec(align(16)) Math::Vector4f value;
    Math::Vector4f scatter;
    ScatterMissScratch()
    {
    }
};

struct ScatterMissVectors
{
    __declspec(align(16)) Vector3 backward;
    __declspec(align(16)) Vector3 missDirection;
    __declspec(align(16)) Math::Vector4f delta;
    __declspec(align(16)) Vector3 radialDirection;
    __declspec(align(16)) Quaternion axisRotation;
    __declspec(align(16)) Vector3 perpendicular;
    ScatterMissVectors()
    {
    }
    ~ScatterMissVectors()
    {
    }
};

struct __declspec(align(16)) StickAttachment
{
    float x, y, z, w;
    int pad[3];
    Quaternion rotation;
    GraphicsStructures::Object *hook;
    StickAttachment()
    {
    }
    ~StickAttachment()
    {
    }
};

struct __declspec(align(16)) StickPositions
{
    Math::Vector4f impact, spawn;
    StickPositions()
    {
    }
};

struct __declspec(align(16)) StickDirection
{
    Vector3 value;
    float w;
    StickDirection()
    {
    }
};

struct __declspec(align(16)) LaunchRotationScratch
{
    Math::Vector4f dir;
    Math::Vector4f d;
    LaunchRotationScratch()
    {
    }
};

struct ProjectileRayHits
{
    ECBase::ECDynArray<unsigned int> ids;
    Math::Vector4f end;
    ProjectileRayHits()
    {
    }
    ~ProjectileRayHits()
    {
    }
};

__forceinline Math::Vector4f SubtractVec4(const Math::Vector4f &a, const Math::Vector4f &b)
{
    Math::Vector4f result;
    *(__m128 *)&result = _mm_sub_ps(*(__m128 *)&a, *(__m128 *)&b);
    return result;
}

__forceinline void AssignRotation(Quaternion &out, const Quaternion &q)
{
    out.x = q.x;
    out.y = q.y;
    out.z = q.z;
    out.w = q.w;
}

__forceinline void AssignOffset(Math::Vector4f &out, const Vector3 &p)
{
    *(Vector3 *)&out = p;
    out.w = 1.0f;
}

static __forceinline ProjectileCache::ProjectileEntry *GetProjectileEntry(ProjectileCache *cache, unsigned int key)
{
    return static_cast<ProjectileCache::ProjectileEntry *>(cache->GetEntry(key));
}

static __forceinline void SetTrailActive(GraphicsStructures::ObjectNodeWeapontrail *trail, bool on)
{
    if (trail->enabled != on)
    {
        trail->curved = false;
        trail->enabled = on;
        trail->resetPending = on;
        trail->fading = !on;
        if (trail->fading)
            trail->fadeProgress = 0.0f;
    }
}

static __forceinline GraphicsStructures::ObjectNode *HoldItemNamed(const ECBase::ECString &name,
                                                                   Graphics::IBaseObject *model)
{
    return model->AsAnimatable()->FindNodeByName(&name);
}

static __forceinline GraphicsStructures::ObjectNode *FindModelNodeByName(Graphics::IBaseObject *model,
                                                                         const ECBase::ECString &name)
{
    return model->AsAnimatable()->FindNodeByName(&name);
}

static __forceinline bool HasAnimById(AnimBase *anim, unsigned int id, const ECBase::ECString &name)
{
    return anim->HasAnimationById(id, const_cast<ECBase::ECString *>(&name));
}

using Math::Vector4f;

static __forceinline __m128 Difference(const Vector4f &a, const Vector4f &b)
{
    return _mm_sub_ps(a.v, b.v);
}

static __forceinline float Length(const Vector4f &vector, Vector4f &components)
{
    components.v = vector.v;
    return (float)sqrt(
        (float)(components.x * components.x + components.y * components.y + components.z * components.z));
}

namespace Math
{
float __cdecl HomogeneousLength(float *v);

}

extern const double DAT_00AE7118;

Vector3f CProjectile::s_gravity(0.0f, 0.0f, kProjectileGravityZ); // 0x00C11840

ProjectileCache g_projectileCache;

#include "World.h"
#include "Math/Vector3f.h"

extern ProjectileCache g_projectileCache;

template __declspec(noinline) bool std::vector<unsigned int>::empty() const;

static __forceinline const float *RayEnd(Math::Vector4f &end, const Math::Vector4f &offset, const Math::Vector4f &to)
{
    end.v = _mm_add_ps(offset.v, to.v);
    return &end.x;
}

static __forceinline const float *Coordinates(const Vector3f &v)
{
    return &v.x;
}

static __forceinline Vector3f ScaleDirection(const Vector3f &v, float width)
{
    return Vector3f(v.x * width, v.y * width, v.z * width);
}

// From src/Game/0x007E67F0_CProjectile_PlaySurfaceHitSound.cpp
// FUNCTION: 0x007E67F0
void CProjectile::PlaySurfaceHitSound(void *hit)
{
    int soundMatType = 0;
    if (g_rules->GetInt(4, projectileRow, 0x35db27aa, &soundMatType))
    {
        if ((((unsigned int *)hit)[9] & 0x1000) == 0)
        {
            SoundManager::Get()->PlayWeaponHitSound(soundMatType, ((int *)hit)[10], (Math::Vector4f *)hit);
        }
    }
}

// From src/Game/0x007E6850_CProjectile_MarkForRemoval.cpp
// FUNCTION: 0x007E6850
void CProjectile::MarkForRemoval()
{
    life = 2;
}

// From src/Game/0x007E6860_CProjectile_StopAttachedEffect.cpp
// FUNCTION: 0x007E6860
void CProjectile::StopAttachedEffect()
{
    if (attachedVfxHandle != -1)
    {
        VfxManager::Get()->Remove(attachedVfxHandle, false);
    }
}

// From src/Game/0x007E6880_CProjectile_SetModelRotation.cpp
// FUNCTION: 0x007E6880
bool CProjectile::SetModelRotation(void *rotation)
{
    return GetAnimation()->SetOrientation(rotation);
}

// From src/Game/0x007E68A0_CProjectile_GetAttackRecord.cpp
// FUNCTION: 0x007E68A0
AttackRecord *CProjectile::GetAttackRecord()
{
    return (AttackRecord *)(records.Get(0));
}

// FUNCTION: 0x007E68B0
CastRecord *CProjectile::GetCastRecord()
{
    return records.GetCastRecord();
}

// From src/Game/0x007E68C0_ProjectileCache_ProjectileEntry_Load.cpp
// FUNCTION: 0x007E68C0
void ProjectileCache::ProjectileEntry::Load()
{
    C2DASource *t = g_rules->gdaStore->FindTable(4);
    if (t != 0)
    {
        t->GetStringByRowId(key, 0xfd8403d5, &modelName);
        t->GetFloatByRowId(key, 0xfd480c46, &acceleration);
        t->GetFloatByRowId(key, 0xdb26d384, &minSpeed);
        t->GetFloatByRowId(key, 0xfd919690, &topSpeed);
        t->GetFloatByRowId(key, 0x796e13b, &impactTimeout);
        t->GetBoolByRowId(key, 0x73e07c85, (unsigned char *)&staticCollisions);
        t->GetBoolByRowId(key, 0x97ca5911, (unsigned char *)&dynamicCollisions);
        t->GetBoolByRowId(key, 0xa2166177, (unsigned char *)&simulation);
        t->GetBoolByRowId(key, 0x7217a33b, (unsigned char *)&alphaFade);
    }
}

// From src/Game/0x007E69B0_CProjectile_AddModelToArea.cpp
// FUNCTION: 0x007E69B0
bool CProjectile::AddModelToArea(CCArea *area)
{
    bool result = false;
    if (area == 0)
    {
        area = g_clientExoApp->GetControlledCreatureArea();
    }
    AnimBase *anim = GetAnimation();
    if (area != 0 && anim != 0)
    {
        if (area->scene != 0)
        {
            anim->AddToScene(area->scene);
            result = true;
        }
    }
    return result;
}

// From src/Game/0x007E6A10_CProjectile_IsInsideCasterSpace.cpp
// FUNCTION: 0x007E6A10
bool CProjectile::IsInsideCasterSpace()
{
    ProjectileCache::ProjectileEntry *row =
        static_cast<ProjectileCache::ProjectileEntry *>(g_projectileCache.GetEntry(projectileRow));
    if (!row->simulation)
    {
        unsigned int caster = casterId;
        CCCreature *creature = g_clientExoApp->GetCreatureById(caster);
        if (creature != 0)
        {
            float limit = (float)(creature->PersonalSpace() + 1.2000000476837158);
            if (distanceFlown < limit)
            {
                return true;
            }
        }
    }
    return false;
}

// From src/Game/0x007E6A80_CProjectile_ComputeStuckPosition.cpp
// FUNCTION: 0x007E6A80
Math::Vector4f CProjectile::ComputeStuckPosition(const Math::Vector4f &hitPoint)
{
    const float embeddedLength = static_cast<float>(0.25 * modelLength + modelLength * ((rand() % 100) / 100.0 * 0.25));
    const float distance = modelLength - embeddedLength;

    Math::Vector4f axisOut;
    Quaternion orient;
    const Vector3 *axis =
        static_cast<Quaternion *>(GetAnimation()->GetOrientation(&orient))->GetYAxis((Vector3 *)&axisOut);
    Math::Vector4f scaled;
    scaled.x = axis->x * distance;
    scaled.y = axis->y * distance;
    scaled.z = axis->z * distance;

    Math::Vector4f result;
    result.v = _mm_add_ps(hitPoint.v, scaled.v);
    return result;
}

#pragma float_control(push)
#pragma float_control(precise, off)

// From src/Game/0x007E6B40_CProjectile_BeginCessation.cpp
// FUNCTION: 0x007E6B40
void CProjectile::BeginCessation()
{
    AnimBase *anim = GetAnimation();
    if (HasAnimById(anim, 0x1f7, L""))
    {
        int len = anim->GetNodeLengthById(0x1f7);
        cessationLength = (float)len * DAT_00AE7118;
        Play(0x1f7, 1.0f, -1.0f, 1);
    }
    int row = projectileRow;
    ProjectileCache::ProjectileEntry *entry = GetProjectileEntry(&g_projectileCache, row);
    if (entry->alphaFade)
    {
        const float minimum = DAT_00B23A50;
        volatile float fadeSeconds =
            minimum < (volatile float &)cessationLength ? (volatile float &)cessationLength : minimum;
        cessationLength = fadeSeconds;
    }
    state = 4;
}

#pragma float_control(pop)

// From src/Game/0x007E6C60_CProjectile_UpdateImpactTimer.cpp
// FUNCTION: 0x007E6C60
void CProjectile::UpdateImpactTimer(float dt)
{
    arrivedSeconds += dt;
    ProjectileCache::ProjectileEntry *entry =
        static_cast<ProjectileCache::ProjectileEntry *>(g_projectileCache.GetEntry(projectileRow));
    if (arrivedSeconds >= entry->impactTimeout)
    {
        BeginCessation();
    }
}

// From src/Game/0x007E6CB0_CProjectile_UpdateCessation.cpp
// FUNCTION: 0x007E6CB0
void CProjectile::UpdateCessation(float dt)
{
    ceasingSeconds = dt + ceasingSeconds;
    ProjectileCache::ProjectileEntry *entry = GetProjectileEntry(&g_projectileCache, projectileRow);
    if (entry->alphaFade)
    {
        if (cessationLength - ceasingSeconds <= 0.75)
        {
            float shown;
            if (ceasingSeconds < cessationLength)
            {
                shown = ceasingSeconds;
            }
            else
            {
                shown = cessationLength;
            }
            float diff = cessationLength - shown;
            float frac = diff / cessationLength;
            AnimBase *anim = GetAnimation();
            anim->SetOpacity(frac, false);
        }
    }
    if (ceasingSeconds >= cessationLength)
    {
        life = 2;
    }
}

// From src/Game/0x007E6D80_CProjectile_GetModelRotation.cpp
// FUNCTION: 0x007E6D80
Quaternion *CProjectile::GetModelRotation(Quaternion *out)
{
    GetAnimation()->GetOrientation(out);
    return out;
}

// From src/Game/0x007E6DA0_CProjectile_GetCasterHoldNode.cpp
// FUNCTION: 0x007E6DA0
GraphicsStructures::ObjectNode *CProjectile::GetCasterHoldNode()
{
    GraphicsStructures::ObjectNode *result = 0;
    CCObject *obj = g_clientExoApp->GetObjectById(casterId);
    if (obj)
    {
        AnimBase *node = obj->GetAnimation();
        if (node)
        {
            Graphics::IBaseObject *holder = node->modelLods->currentModel;
            if (holder)
            {
                if (casterHook != 0)
                {
                    result = static_cast<GraphicsStructures::ObjectNode *>(holder->FindCrustHookNode(casterHook));
                }
                else if (holder->AsAnimatable())
                {
                    result = HoldItemNamed(L"Prop01", holder);
                }
            }
        }
    }
    return result;
}

// From src/Game/0x007E6EA0_CProjectile_GetSourcePosition.cpp
// FUNCTION: 0x007E6EA0
Math::Vector4f *CProjectile::GetSourcePosition(Math::Vector4f *out)
{
    Math::Vector4f *__restrict o = out;
    o->x = sourcePosition.x;
    o->y = sourcePosition.y;
    o->z = sourcePosition.z;
    CCObject *obj;
    if (casterId != 0xffffffff && (obj = g_clientExoApp->GetObjectById(casterId)) != 0)
    {
        o->v = obj->position.v;
    }
    return out;
}

// From src/Game/0x007E6F00_CProjectile_GetTargetHookNode.cpp
// FUNCTION: 0x007E6F00
GraphicsStructures::ObjectNode *CProjectile::GetTargetHookNode()
{
    GraphicsStructures::ObjectNode *result = 0;
    CCObject *obj = g_clientExoApp->GetObjectById(targetId);
    if (obj != 0)
    {
        AnimBase *r = obj->GetAnimation();
        if (r != 0)
        {
            Graphics::IBaseObject *node = r->modelLods->currentModel;
            if (node != 0)
            {
                void *hook = node->FindCrustHookNode(targetHook);
                if (hook == 0)
                {
                    targetHook = 1;
                    hook = node->FindCrustHookNode(1);
                }
                result = static_cast<GraphicsStructures::ObjectNode *>(hook);
            }
        }
    }
    return result;
}

// From src/Game/0x007E6F70_CProjectile_AttachToHoldNode.cpp
// FUNCTION: 0x007E6F70
void CProjectile::AttachToHoldNode()
{
    CCObject *obj = g_clientExoApp->GetObjectById(casterId);
    if (obj != 0)
    {
        AnimBase *a = obj->GetAnimation();
        if (a != 0)
        {
            Graphics::IBaseObject *t = a->modelLods->currentModel;
            if (t != 0)
            {
                Graphics::IAnimatable *iVar4 = t->AsAnimatable();
                if (iVar4 != 0)
                {
                    AnimBase *a2 = GetAnimation();
                    Graphics::IBaseObject *piVar1 = a2->modelLods->currentModel;
                    GraphicsStructures::ObjectNode *piVar6 = GetCasterHoldNode();
                    if (piVar1 != 0 && piVar6 != 0)
                    {
                        __declspec(align(16)) Math::VectorUA4f afStack;
                        Math::Vector4f::ScaledXYZ(&afStack.x, &Math::Vector4f::UnitZW()->x, holdOffset);
                        if (piVar1->AttachToObjectNode(static_cast<GraphicsStructures::Object *>(iVar4), piVar6,
                                                       static_cast<const ECBase::ECString *>(piVar6->GetName()),
                                                       &afStack, 0))
                        {
                            goto LAB_skip;
                        }
                    }
                }
            }
        }
    }
    SetPosition(&sourcePosition, false);
LAB_skip:
    if (attachedVfxRow != 0)
    {
        ScopedVisualEffectParams s;
        s.f0 = attachedVfxRow;
        s.owner = CGameObject_data.Get();
        attachedVfxHandle = VfxManager::Get()->Place(&s, -1, 0, 0, 0, 0);
    }
    if (state == 0)
    {
        state = 1;
    }
}

// From src/Game/0x007E70E0_CProjectile_DetachFromTarget.cpp
// FUNCTION: 0x007E70E0
void CProjectile::DetachFromTarget()
{
    GraphicsStructures::ObjectNode *hook = GetTargetHookNode();
    if (hook != 0)
    {
        Graphics::IBaseObject *o = GetAnimation()->modelLods->currentModel;
        if (o != 0)
            o->DetachFromNode(hook);
    }
    stuckInTarget = false;
}

// From src/Game/0x007E7120_CProjectile_GetDestination.cpp
// FUNCTION: 0x007E7120
Math::Vector4f *CProjectile::GetDestination(Math::Vector4f *out)
{
    out->x = destination.x;
    out->y = destination.y;
    out->z = destination.z;
    if (targetId != 0xffffffff)
    {
        GraphicsStructures::ObjectNode *hook = GetTargetHookNode();
        if (hook != 0)
        {
            __declspec(align(16)) Math::Vector4f tmp(0.0f, 0.0f, 0.0f, 1.0f);
            hook->GetWorldTranslation(&tmp.x);
            out->NormalizedW(&tmp.x);
            return out;
        }
        CCObject *obj = g_clientExoApp->GetObjectById(targetId);
        if (obj != 0)
        {
            out->v = obj->position.v;
        }
    }
    return out;
}

// From src/Game/0x007E71C0_CProjectile_QueueAbilityCastImpact.cpp
// FUNCTION: 0x007E71C0
void CProjectile::QueueAbilityCastImpact(CGameObject *receiver, ECBase::ECDynArray<unsigned int> *hitObjects)
{
    Quaternion rotation;
    __declspec(align(16)) Math::Vector4f yAxis;
    CastRecord *piVar1 = GetCastRecord();
    CScriptEvent *ev = new CScriptEvent();
    ev->type = 0x1f;
    ev->creator = CGameObject_data.Get();
    ev->SetObject(0, eventTargetId);
    ev->SetObject(1, 0xffffffff);
    Abilities *ab = (Abilities *)receiver->GetCreature();
    if (ab != 0)
    {
        ab->SetItemObjectForAbility(ev, piVar1->ability, piVar1->itemId, 1);
    }
    ev->SetInteger(0, piVar1->ability);
    ev->SetInteger(1, piVar1->result);
    ev->SetVector(0, &position);
    ev->SetVector(1, (Math::Vector4f *)GetModelRotation(&rotation)->GetYAxis((Vector3 *)&yAxis));
    if (hitObjects == 0)
    {
        ev->SetObject(2, piVar1->targetId);
    }
    else
    {
        for (unsigned int i = 0; i < hitObjects->size(); ++i)
        {
            ev->SetObject(i + 2, (*hitObjects)[i]);
        }
    }
    ev->ownScript = L"ability_core";
    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, receiver->CGameObject_data.Get(),
                                                receiver->CGameObject_data.Get(), 10, ev);
}

// FUNCTION: 0x007E7390
bool CProjectile::LoadModel()
{
    if (projectileRow == 0)
    {
        return false;
    }
    ProjectileCache::ProjectileEntry *entry =
        static_cast<ProjectileCache::ProjectileEntry *>(g_projectileCache.GetEntry(projectileRow));
    ECBase::ECString modelName(*reinterpret_cast<const ECBase::ECString *>(&entry->modelName));
    vf70(modelName.c_str());
    AnimBase *anim = GetAnimation();
    if (anim->modelLods->currentModel != 0)
    {
        anim->Unload();
    }
    if (!anim->LoadModel(&modelName, (unsigned int)-1, -1, 0, &position, &placementRotation, 0))
    {
        MarkForRemoval();
        return false;
    }
    anim->AddTree(modelName + ".anb", 5);
    Graphics::IBaseObject *model = anim->modelLods->currentModel;
    if (model != 0)
    {
        Math::Vector4f c0(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c1(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c2(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c3(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c4(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c5(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c6(0.0f, 0.0f, 0.0f, 1.0f);
        Math::Vector4f c7(0.0f, 0.0f, 0.0f, 1.0f);
        model->GetWorldBoundingBoxCorners(&c0, &c1, &c2, &c3, &c4, &c5, &c6, &c7);
        Math::Vector4f d;
        modelLength = Math::HomogeneousLength(&Math::Vector4f::SubHomogeneous(&d, &c1, &c0)->x);
        modelWidth = Math::HomogeneousLength(&Math::Vector4f::SubHomogeneous(&d, &c1, &c2)->x);
    }
    return true;
}

// From src/Game/0x007E7680_CProjectile_ReleaseModelAndEffects.cpp
// FUNCTION: 0x007E7680
void CProjectile::ReleaseModelAndEffects()
{
    if (stuckInTarget == true)
    {
        DetachFromTarget();
    }
    unsigned int objectId = CGameObject_data.Get();
    VfxManager::Get()->RemoveEffectsOfObject(objectId, false);
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        anim->Unload();
    }
}

// FUNCTION: 0x007E76D0
void CProjectile::ScatterMissAim()
{
    ScatterMissScratch scratch;
    ScatterMissVectors vectors;
    __declspec(align(16)) Vector4f targetPosition;
    Vector3 &backward = vectors.backward;
    Vector3 &missDirection = vectors.missDirection;
    Vector4f &delta = vectors.delta;
    Vector3 &radialDirection = vectors.radialDirection;
    Quaternion &axisRotation = vectors.axisRotation;
    Vector3 &perpendicular = vectors.perpendicular;
    float &scale = scratch.scatter.w;

    {
        __declspec(align(16)) Vector4f result;
        GetDestination(&result);
        targetPosition.v = result.v;
    }

    delta.v = Difference(targetPosition, position);
    {
        Vector3 &normal = (Vector3 &)scratch.value;
        Vector3::Normalized(&normal, (Vector3 *)&delta);
        backward.x = -normal.x;
        backward.y = -normal.y;
        backward.z = -normal.z;
        const Vector3f &up = Vector3f::UnitZ();
        normal.x = up.z * backward.y - up.y * backward.z;
        normal.y = up.x * backward.z - up.z * backward.x;
        normal.z = up.y * backward.x - up.x * backward.y;
        Vector3::Normalized(&perpendicular, &normal);
    }

    axisRotation.FromAxisAngle(&backward.x, (float)(-(rand() % 180)) * 0.017453279346227646);
    Quaternion::RotateVector(&radialDirection, &axisRotation, &perpendicular);

    delta.v = Difference(targetPosition, position);
    scale = (float)(1.0 < Length(delta, scratch.value) / kProjectileScatterDistance
                        ? 1.0
                        : Length(delta, scratch.value) / kProjectileScatterDistance);
    scale = (float)((double)rand() / 32767.0) * scale;
    float scatterScale = scale < 0.20000000298023224 ? DAT_00B23A44 : scale;

    __m128 origin = position.v;
    Vector4f &offset = scratch.value;
    offset.x = scatterScale * radialDirection.x;
    offset.y = scatterScale * radialDirection.y;
    offset.z = scatterScale * radialDirection.z;
    delta.v = _mm_sub_ps(_mm_add_ps(offset.v, targetPosition.v), origin);
    Vector3::Normalized(&missDirection, (Vector3 *)&delta);

    __declspec(align(16)) Vector4f reach;
    reach.x = (float)(missDirection.x * 1000.0);
    reach.y = (float)(missDirection.y * 1000.0);
    reach.z = (float)(missDirection.z * 1000.0);
    destination.v = _mm_add_ps(reach.v, position.v);

    Quaternion modelRotation =
        Quaternion::FromYawPitchRoll(Vector3::ToAngle(missDirection), Vector3::Elevation(&missDirection), 0.0f);
    SetModelRotation(&modelRotation);
    targetId = 0xffffffff;
}

// From src/Game/0x007E79D0_CProjectile_StickInTarget.cpp
// FUNCTION: 0x007E79D0
void CProjectile::StickInTarget(CCObject *hitObject)
{
    static const wchar_t *s_spawnHookNodeName = L"spawnhook";
    static const wchar_t *s_impactHookNodeName = L"impacthook";
    StickAttachment attachment;
    GraphicsStructures::ObjectNode *target = GetTargetHookNode();
    if (!target)
        return;
    AnimBase *a = hitObject->GetAnimation();
    AnimBase *b = GetAnimation();
    Graphics::IBaseObject *first = a->modelLods->currentModel;
    GraphicsStructures::Object *hook = static_cast<GraphicsStructures::Object *>(first->AsAnimatable());
    Graphics::IBaseObject *model = b->modelLods->currentModel;
    attachment.hook = hook;
    if (!model)
        return;
    Math::Vector4f &offset = *(Math::Vector4f *)&attachment.x;
    Quaternion &rotation = attachment.rotation;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 0.0f;
    offset.w = 1.0f;
    rotation.x = 0.0f;
    rotation.y = 0.0f;
    rotation.z = 0.0f;
    rotation.w = 1.0f;
    GraphicsStructures::ObjectNode *spawn = FindModelNodeByName(model, s_spawnHookNodeName);
    GraphicsStructures::ObjectNode *impact = FindModelNodeByName(model, s_impactHookNodeName);
    if (spawn && impact)
    {
        StickPositions positions;
        Math::Vector4f &spawnPos = positions.spawn;
        Math::Vector4f &impactPos = positions.impact;
        spawnPos.x = 0.0f;
        spawnPos.y = 0.0f;
        spawnPos.z = 0.0f;
        spawnPos.w = 1.0f;
        impactPos.x = 0.0f;
        impactPos.y = 0.0f;
        impactPos.z = 0.0f;
        impactPos.w = 1.0f;
        spawn->GetWorldTranslation(&spawnPos.x);
        impact->GetWorldTranslation(&impactPos.x);
        Quaternion inverse(0, 0, 0, 1);
        target->UpdateAndGetWorldRotation(&inverse.x);
        Quaternion orientation;
        b->GetOrientation(&orientation);
        inverse.x = -inverse.x;
        inverse.y = -inverse.y;
        inverse.z = -inverse.z;

        StickDirection direction;
        Vector3 &v = direction.value;
        v.FromHomogeneous(Math::Vector4f::SubHomogeneous(&Vector4Scratch().value, &spawnPos, &impactPos));
        int type = GetAttackRecord()->result;
        if (type == 5 || type == 3)
        {
            Math::Vector4f dest;
            *(__m128 *)&v = *(__m128 *)&SubtractVec4(position, *GetDestination(&dest));
        }
        AssignOffset(offset, *Quaternion::RotateVector(&Vector3(), &inverse, &v));
        {
            Quaternion product;
            AssignRotation(rotation, *Quaternion::Multiply(&product, inverse, orientation));
        }
    }
    stuckInTarget = model->AttachToObjectNode(
        attachment.hook, target, static_cast<const ECBase::ECString *>(target->GetName()),
        reinterpret_cast<const Math::VectorUA4f *>(&offset), reinterpret_cast<const Math::VectorUA4f *>(&rotation));
}

// From src/Game/0x007E7CF0_CProjectile_ComputeLaunchAngle.cpp
// FUNCTION: 0x007E7CF0
float CProjectile::ComputeLaunchAngle()
{
    static const double s_gravity = -9.8100004196167;
    float angle = 0.0f;
    float h, dist;
    {
        Math::Vector4f src(position.x, position.y, position.z);
        Math::Vector4f dest;
        GetDestination(&dest);
        h = dest.z - src.z;
        dest.z = src.z = 0.0f;
        src.v = _mm_sub_ps(dest.v, src.v);
        float len = src.x * src.x + src.y * src.y + src.z * src.z;
        dist = sqrtf(len);
    }
    if (dist > 1e-6f)
    {
        float v = initialSpeed;
        float g = (float)(mass * s_gravity);
        double t = dist * g;
        float v4 = (float)pow((double)v, 4.0);
        float disc = v4 - (dist * t - (2.0 * h) * v * v) * g;
        if (disc > 0.0f)
        {
            float s = sqrtf(disc);
            double v2 = v * v;
            float a = (float)fabs(atan((float)((v2 + s) / t)));
            float b = (float)fabs(atan((float)((v2 - s) / t)));
            angle = !wideAngle ? (a < b ? a : b) : (a > b ? a : b);
        }
        else
        {
            MarkForRemoval();
        }
    }
    return (float)(angle * 57.29582595825195);
}

// From src/Game/0x007E7F20_CProjectile_GetLaunchRotation.cpp
// FUNCTION: 0x007E7F20
Quaternion CProjectile::GetLaunchRotation()
{
    LaunchRotationScratch s;
    Math::Vector4f *p = GetDestination(&s.d);
    _mm_store_ps((float *)&s.d, _mm_sub_ps(p->v, position.v));
    Vector3::Normalized((Vector3 *)&s.dir, (const Vector3 *)&s.d);
    unsigned int row = projectileRow;
    ProjectileCache::ProjectileEntry *entry =
        static_cast<ProjectileCache::ProjectileEntry *>(g_projectileCache.GetEntry(row));
    float angle;
    if (!entry->simulation)
    {
        angle = Vector3::Elevation((const Vector3 *)&s.dir);
    }
    else
    {
        angle = ComputeLaunchAngle();
    }
    return Quaternion::FromYawPitchRoll(Vector3::ToAngle(*(const Vector3 *)&s.dir), angle, 0.0f);
}

// From src/Game/0x007E7FC0_CProjectile_SetWeaponTrailsActive.cpp
// FUNCTION: 0x007E7FC0
void CProjectile::SetWeaponTrailsActive(bool active)
{
    if (attachedVfxHandle == -1)
    {
        Graphics::IBaseObject *model = GetAnimation()->modelLods->currentModel;
        if (model != 0)
        {
            static ECBase::ECDynArray<Graphics::IRenderableNode *> s_trailObjects(0);
            s_trailObjects.resize(0);
            model->GetNodesOfKind(0x15, &s_trailObjects);
            for (unsigned int i = 0; i < s_trailObjects.InlineSize(); ++i)
            {
                Graphics::IRenderableNode **element = &s_trailObjects.CheckedAt(i);
                _ReadWriteBarrier(); // the exe takes the element's address before it
                                     // reads it
                Graphics::IRenderableNode *node = *element;
                SetTrailActive(static_cast<GraphicsStructures::ObjectNodeWeapontrail *>(node), active);
            }
        }
    }
}

// FUNCTION: 0x007E80E0
void CProjectile::Launch()
{
    g_rules->GetFloat(4, projectileRow, 0x90fc93bb, &mass);
    g_rules->GetFloat(4, projectileRow, 0x883650aa, &initialSpeed);
    GraphicsStructures::ObjectNode *holdNode;
    Graphics::IBaseObject *model;
    if (g_clientExoApp->GetObjectById(casterId) != 0 &&
        (holdNode = GetCasterHoldNode(), (model = animBase->modelLods->currentModel) != 0))
    {
        // the scratch vectors are 16-aligned temporaries (the frame packs them with
        // the velocity's and the launch rotation's)
        Math::Vector4f place = model->GetPlace();
        Quaternion rotation = model->GetOrientation();
        model->DetachFromNode(holdNode);
        SetPosition(static_cast<Math::Vector4f *>(((Vector3 *)&Math::Vector4f())->FromHomogeneous(&place)), false);
        SetModelRotation(&rotation);
    }
    else
    {
        SetPosition(GetSourcePosition(&Math::Vector4f()), false);
        SetModelRotation(&GetLaunchRotation());
        animBase->SetPosition((Vector3 *)&position);
    }
    if (GetAttackRecord()->result == 3)
    {
        ScatterMissAim();
    }
    animBase->SetOpacity(1.0f, false);
    Graphics::IBaseObject *model2 = animBase->modelLods->currentModel;
    if (model2 != 0)
    {
        model2->SetFlagBits(1);
    }
    SetWeaponTrailsActive(true);
    Play(0x1f5, 1.0f, -1.0f, 1);
    float speed = initialSpeed;
    Vector3 *d = GetModelRotation(&Quaternion())->GetYAxis((Vector3 *)&Math::Vector4f());
    velocity.v = Math::Vector4f(speed * d->x, d->y * speed, speed * d->z).v;
    ECBase::ECString sound;
    if (g_rules->GetString(4, projectileRow, 0xe9d96d07, &sound) && sound.size() != 0)
    {
        if (flyingSound == 0)
        {
            flyingSound = new SoundEventInstance();
        }
        flyingSound->Stop(false);
        flyingSound->Set3DPosition(&position);
        flyingSound->Resolve(sound, false, false, 0);
        flyingSound->Start(0, false);
    }
    launched = true;
}

// From src/Game/0x007E8410_CProjectile_CProjectile.cpp
// FUNCTION: 0x007E8410
CProjectile::CProjectile()
    : CCObject(9, -1), velocity(0.0f, 0.0f, 0.0f), reportedObjects(0), sourcePosition(0.0f, 0.0f, 0.0f),
      destination(0.0f, 0.0f, 0.0f), onHitEvents(0)
{
    holdOffset = 0.0f;
    modelLength = 0.0f;
    modelWidth = 0.0f;
    mass = 0.0f;
    launched = false;
    initialSpeed = 0.0f;
    stuckInTarget = false;
    distanceFlown = 0.0f;
    projectileRow = 0;
    arrivedSeconds = 0.0f;
    targetHook = 0;
    ceasingSeconds = 0.0f;
    attachedVfxRow = 0;
    cessationLength = 0.0f;
    ammoBaseItem = 0;
    casterHook = 2;
    fromAbility = false;
    wideAngle = false;
    usesAmmunition = false;
    impactEvent = 0;
    life = 0;
    state = 0;
    flyingSound = 0;
    casterId = 0xffffffff;
    targetId = 0xffffffff;
    eventTargetId = 0xffffffff;
    attachedVfxHandle = -1;
    CreateAnimBase(1);
}

#pragma inline_depth(1)

// From src/Game/0x007E8600_CProjectile_CProjectile.cpp
// FUNCTION: 0x007E8600
CProjectile::~CProjectile()
{
    SoundEventInstance *sound = flyingSound;
    if (sound != 0)
    {
        sound->~SoundEventInstance();
        ::operator delete(sound);
        flyingSound = 0;
    }
    if (impactEvent != 0)
    {
        delete impactEvent;
        impactEvent = 0;
    }
    onHitEvents.DeleteAllVirtual(0);
    ReleaseModelAndEffects();
}

#pragma inline_depth()

// From src/Game/0x007E8700_CProjectile_Start.cpp
// FUNCTION: 0x007E8700
void CProjectile::Start(CCArea *area)
{
    if (area != 0)
    {
        areaId = area->CGameObject_data.Get();
    }
    else
    {
        CCArea *pvVar2 = g_clientExoApp->GetControlledCreatureArea();
        if (pvVar2 != 0)
        {
            areaId = pvVar2->CGameObject_data.Get();
        }
    }
    AddModelToArea(area);
    life = 1;
    unsigned char flag = 0;
    g_rules->GetBool(4, projectileRow, 0x6484b80, &flag);
    if (flag)
    {
        animBase->SetOpacity(0.0f, false);
        Graphics::IBaseObject *c = animBase->modelLods->currentModel;
        if (c != 0)
        {
            c->ClearFlagBits(1);
        }
    }
    SetWeaponTrailsActive(false);
    AttachToHoldNode();
    this->vf64();
}

// From src/Game/0x007E87C0_CProjectile_RaiseAttackImpact.cpp
// FUNCTION: 0x007E87C0
void CProjectile::RaiseAttackImpact(CGameObject *object, ECBase::ECDynArray<unsigned int> *hitIds)
{
    AttackRecord *rec = GetAttackRecord();
    CScriptEvent *ev = new CScriptEvent();
    ev->type = 0x1d;
    ev->creator = CGameObject_data.Get();
    ev->SetObject(0, eventTargetId);
    ev->SetInteger(0, rec->result);
    ev->SetInteger(1, rec->effectId);
    ev->SetInteger(2, ammoBaseItem);
    ev->SetVector(0, &position);
    __declspec(align(16)) Math::Vector4f yAxis;
    __declspec(align(16)) Quaternion rot;
    ev->SetVector(1, (Math::Vector4f *)GetModelRotation(&rot)->GetYAxis((Vector3 *)&yAxis));
    if (hitIds == 0)
    {
        ev->SetObject(1, rec->targetId);
    }
    else
    {
        for (unsigned int i = 0; i < hitIds->size(); ++i)
        {
            ev->SetObject(i + 1, (*hitIds)[i]);
        }
    }
    g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, object->CGameObject_data.Get(), object->CGameObject_data.Get(),
                                                10, ev);
    int code = rec->result;
    if (code != 0 && code != 3 && code != 5)
    {
        for (unsigned int k = 0; k < onHitEvents.InlineSize(); ++k)
        {
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, object->CGameObject_data.Get(),
                                                        object->CGameObject_data.Get(), 10, onHitEvents[k]);
        }
        onHitEvents.Clear(false);
    }
}

// From src/Game/0x007E89F0_CProjectile_RaiseImpact.cpp
// FUNCTION: 0x007E89F0
void CProjectile::RaiseImpact(ECBase::ECDynArray<unsigned int> *hitIds)
{
    if (eventTargetId == 0xffffffff)
    {
        eventTargetId = casterId;
    }
    CCObject *object = g_clientExoApp->GetObjectById(eventTargetId);
    if (object != 0)
    {
        CScriptEvent *ev = impactEvent;
        if (ev != 0 && ev->type != 0)
        {
            ev->creator = CGameObject_data.Get();
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, object->CGameObject_data.Get(),
                                                        object->CGameObject_data.Get(), 10, impactEvent);
            impactEvent = 0;
            return;
        }
        if (fromAbility)
        {
            QueueAbilityCastImpact(object, hitIds);
            return;
        }
        RaiseAttackImpact(object, hitIds);
    }
}

// From src/Game/0x007E8AB0_ProjectileCache_ProjectileEntry_ProjectileEntry.cpp
// FUNCTION: 0x007E8AB0
ProjectileCache::ProjectileEntry::ProjectileEntry()
{
    acceleration = 0.0f;
    staticCollisions = false;
    minSpeed = 0.0f;
    dynamicCollisions = false;
    topSpeed = 0.0f;
    simulation = false;
    impactTimeout = 0.0f;
    alphaFade = false;
}

// From src/Game/0x007E8B30_ProjectileCache_CreateEntry.cpp
// FUNCTION: 0x007E8B30
ProjectileCache::ProjectileEntry *ProjectileCache::CreateEntry()
{
    return new ProjectileEntry();
}

ProjectileCache *CreateProjectileCacheForVerification()
{
    return new ProjectileCache;
}

class __declspec(novtable) ProjectileCache::ProjectileEntry;

// From src/Game/0x007E8BA0_ProjectileCache_ProjectileEntry_ProjectileEntry.cpp
// FUNCTION: 0x007E8BA0
ProjectileCache::ProjectileEntry::~ProjectileEntry()
{
}

// FUNCTION: 0x007E8C10
bool CProjectile::SweepCollision(Math::Vector4f *outHitPoint, unsigned int *outHitObject, Math::Vector4f *from,
                                 Math::Vector4f *to)
{
    int row = projectileRow;
    if (static_cast<ProjectileCache::ProjectileEntry *>(g_projectileCache.GetEntry(row))->staticCollisions &&
        !IsInsideCasterSpace())
    {
        World::HitResult hit;
        World *staticWorld = g_clientExoApp->world;
        if (staticWorld->RaycastClosest(&hit, &from->x, &to->x, kProjectileStaticMask) == true)
        {
            outHitPoint->v = _mm_load_ps(&hit.positionX);
            if (hit.type == 1)
            {
                PlaySurfaceHitSound(&hit);
                return true;
            }
            if (hit.type == 2 && hit.id != targetId && hit.id != casterId)
            {
                *outHitObject = hit.id;
                return true;
            }
        }
    }

    row = projectileRow;
    if (static_cast<ProjectileCache::ProjectileEntry *>(g_projectileCache.GetEntry(row))->dynamicCollisions)
    {
        ProjectileRayHits query;
        ECBase::ECDynArray<unsigned int> &ids = query.ids;
        World *centerWorld = g_clientExoApp->world;
        centerWorld->RaycastObjectIds(&ids, &from->x, &to->x, kProjectileDynamicMask);
        if (modelWidth > kProjectileMinModelWidth)
        {
            const Vector3f dir = Vector3::Normalized(Vector3f(to->v) - Vector3f(from->v));
            const Vector3f &(*const unitZ)() = &Vector3f::UnitZ;
            const Vector3f &up = unitZ();
            const Vector3f side = Vector3::Normalized(
                Vector3f(up.z * dir.y - up.y * dir.z, up.x * dir.z - up.z * dir.x, up.y * dir.x - up.x * dir.y));
            g_clientExoApp->world->RaycastObjectIds(
                &ids, Coordinates(Vector3f(from->v) + ScaleDirection(side, modelWidth)),
                RayEnd(query.end, Math::Vector4f(ScaleDirection(side, modelWidth).simd), *to), kProjectileDynamicMask);
            g_clientExoApp->world->RaycastObjectIds(
                &ids, Coordinates(Vector3f(from->v) + ScaleDirection(-side, modelWidth)),
                RayEnd(query.end, Math::Vector4f(ScaleDirection(-side, modelWidth).simd), *to), kProjectileDynamicMask);
        }

        for (unsigned int i = 0; i < reportedObjects.InlineSize(); ++i)
            ids.RemoveValue(reportedObjects[i]);
        const unsigned int &target = targetId;
        ids.RemoveValue(target);
        const unsigned int &caster = casterId;
        ids.RemoveValue(caster);
        const bool found = !ids.empty();
        if (found)
            RaiseImpact(&ids);
        for (unsigned int j = 0; j < ids.InlineSize(); ++j)
            reportedObjects.push_back(ids[j]);
    }
    return false;
}

// From src/Game/0x007E90B0_CProjectile_Arrive.cpp
// FUNCTION: 0x007E90B0
void CProjectile::Arrive(void *position)
{
    float zero = 0.0f;
    RaiseImpact(0);
    SetWeaponTrailsActive(false);
    StopAttachedEffect();
    CCObject *hitObject = g_clientExoApp->GetObjectById(targetId);
    if (hitObject != 0)
    {
        int row = projectileRow;
        ProjectileCache::ProjectileEntry *entry =
            static_cast<ProjectileCache::ProjectileEntry *>(g_projectileCache.GetEntry(row));
        if (entry->impactTimeout > zero)
        {
            StickInTarget(hitObject);
        }
        int local = 0;
        if (g_rules->GetInt(4, projectileRow, 0x35db27aa, &local))
        {
            hitObject->PlayImpactSound(local, reinterpret_cast<int>(position));
        }
    }
    if (flyingSound != 0)
    {
        flyingSound->Stop(false);
    }
    state = 3;
}

typedef ProjectileCache::ProjectileEntry Row;

static __forceinline Row *Lookup(unsigned key)
{
    return static_cast<Row *>(g_projectileCache.GetEntry(key));
}

typedef __declspec(align(16)) Math::Vector4f Vector;

static __forceinline __m128 Packed(const Math::Vector4f &v)
{
    return _mm_load_ps(&v.x);
}

static __forceinline void Store(Math::Vector4f &out, __m128 v)
{
    _mm_store_ps(&out.x, v);
}

static __forceinline float RemainingW(__m128 d0, const Math::Vector4f &p)
{
    Vector d;
    d.v = _mm_sub_ps(d0, p.v);
    return sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
}

// FUNCTION: 0x007E9170
void CProjectile::UpdateFlying(float step)
{
    if (!launched)
    {
        Launch();
        return;
    }
    __m128 destV;
    unsigned int key;
    Vector from;
    Vector *pos;
    Vector *v;
    Vector newPos;
    bool hit;
    float travelled;
    {
        Vector toDest;
        {
            Vector tmp;
            GetDestination(&tmp);
            key = projectileRow;
            pos = &position;
            from.x = pos->x;
            float fromY = pos->y;
            from.y = fromY;
            from.z = pos->z;
            toDest.v = _mm_sub_ps(tmp.v, from.v);
            destV = tmp.v;
        }
        Vector newVel;
        Row *row = Lookup(key);
        v = &velocity;
        __m128 updated;
        if (!row->simulation)
        {
            float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
            float len = sqrtf(lenSq);
            key = projectileRow;
            row = Lookup(key);
            float speed = row->acceleration * step + len;
            key = projectileRow;
            row = Lookup(key);
            float clamped;
            if (speed > row->minSpeed)
                clamped = speed;
            else
            {
                key = projectileRow;
                row = Lookup(key);
                clamped = row->minSpeed;
            }
            key = projectileRow;
            row = Lookup(key);
            if (clamped < row->topSpeed)
            {
                key = projectileRow;
                row = Lookup(key);
                if (!(speed > row->minSpeed))
                {
                    key = projectileRow;
                    row = Lookup(key);
                    speed = row->minSpeed;
                }
            }
            else
            {
                key = projectileRow;
                row = Lookup(key);
                speed = row->topSpeed;
            }
            Vector dir;
            Vector3 *normalized = Vector3::Normalized((Vector3 *)&dir, (Vector3 *)&toDest);
            newVel.x = normalized->x * speed;
            newVel.y = normalized->y * speed;
            newVel.z = normalized->z * speed;
            updated = Packed(newVel);
        }
        else
        {
            float gravityScale = mass;
            newVel.x = gravityScale * s_gravity.x;
            newVel.y = gravityScale * s_gravity.y;
            newVel.z = gravityScale * s_gravity.z;
            Vector gravityStep;
            gravityStep.x = newVel.x * step;
            gravityStep.y = newVel.y * step;
            gravityStep.z = newVel.z * step;
            updated = _mm_add_ps(Packed(*v), Packed(gravityStep));
        }
        __m128 origin = Packed(from);
        Store(*v, updated);
        Vector &delta = newVel;
        delta.x = v->x * step;
        delta.y = v->y * step;
        delta.z = v->z * step;
        __m128 next = _mm_add_ps(Packed(delta), origin);
        Store(newPos, next);
        Vector moveV;
        moveV.v = _mm_sub_ps(next, origin);
        float moveLenSq = moveV.x * moveV.x + moveV.y * moveV.y + moveV.z * moveV.z;
        float moveLen = sqrtf(moveLenSq);
        float destLenSq = toDest.x * toDest.x + toDest.y * toDest.y + toDest.z * toDest.z;
        float destLen = sqrtf(destLenSq);
        if (moveLen > destLen)
            Store(newPos, destV);

        Vector &hitPoint = toDest;
        hitPoint.x = 0.0f;
        hitPoint.y = 0.0f;
        hitPoint.z = 0.0f;
        {
            unsigned int hitId;
            hit = SweepCollision(&hitPoint, &hitId, &from, &newPos);
            if (hit == true)
            {
                Store(newPos, Packed(ComputeStuckPosition(hitPoint)));
                targetId = hitId;
                AttackRecord *rec = GetAttackRecord();
                if (rec->result != 3)
                    rec->result = 5;
            }
        }
        SetPosition(&newPos, false);
        __m128 previous = Packed(from);
        Store(toDest, _mm_sub_ps(*(const __m128 *)pos, previous));
        Vector &moved = toDest;
        float travelledSq = moved.x * moved.x + moved.y * moved.y + moved.z * moved.z;
        travelled = sqrtf(travelledSq);
        distanceFlown += travelled;
        if (flyingSound)
        {
            flyingSound->Set3DPosition(&position);
            flyingSound->Set3DVelocity(v);
        }
    }
    bool stopped = travelled < 1.0e-6f;
    key = projectileRow;
    Row *row = Lookup(key);
    bool arrived = !row->simulation && RemainingW(destV, *pos) < DAT_00B23A4C;
    if (!stopped && !hit && !arrived)
    {
        Vector dirW;
        Vector3 &dirV = *(Vector3 *)&dirW;
        Vector3::Normalized(&dirV, (Vector3 *)v);
        __declspec(align(16)) Quaternion q =
            Quaternion::FromYawPitchRoll(Vector3::ToAngle(dirV), Vector3::Elevation(&dirV), 0.0f);
        SetModelRotation(&q);
        return;
    }
    Arrive(&newPos);
}

// From src/Game/0x007E9630_CProjectile_Update.cpp
// FUNCTION: 0x007E9630
void CProjectile::Update(float param_1)
{
    if (1000.0 < distanceFlown)
    {
        BeginCessation();
    }
    switch (state)
    {
    case 1:
        return;
    case 2:
        UpdateFlying(param_1);
        return;
    case 3:
        UpdateImpactTimer(param_1);
        return;
    case 4:
        UpdateCessation(param_1);
        return;
    }
}

int CProjectile::vf1C0(int, int)
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CProjectile::RestoreState()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CProjectile::Update()
{
}
