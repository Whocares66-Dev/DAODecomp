#include "PCH/AnimationPCH.h"
#include "LookAt.h"
#include <xmmintrin.h>
#include "Quaternion.h"
#include "Math/VectorUA4f.h"
#include "Math/Vector3.h"
#include "CCObject.h"
#include "CCCreature.h"
#include "CCCombatData.h"
#include "CClientExoApp.h"
#include "CProjectile.h"
#include "Graphics/IAnimatableNode.h"
#include "GraphicsStructures/Object.h"
#include "LookAt/AimInfo.h"
#include "Math/Vector4f.h"
#include <math.h>
#include "LookAt/PartConfig.h"
#include "CRules.h"
#include "PartLookAtController.h"

extern CRules *g_rules;

float g_lookDistanceLimitsSquared[4];

namespace Animation
{
void __cdecl InitializeLookAtThresholds(void);

} // namespace Animation
static __forceinline void SetPartTurnSpeedMultiplier(PartLookAtController &part, float multiplier)
{
    const LookAt::PartConfig *settings = static_cast<const LookAt::PartConfig *>(part.settings);
    part.speedMultiplier = multiplier;
    part.minSpeed = settings->minSpeed * multiplier;
    part.maxSpeed = settings->maxSpeed * multiplier;
    part.speed = -1.0f;
}

static __forceinline float ClampLookAtAngle(float value, float maximum, float minimum)
{
    return (value > minimum ? value : minimum) < maximum ? (value > minimum ? value : minimum) : maximum;
}

static __forceinline SEffectsHolder *GetEffectsHolder(CCCreature *creature)
{
    __assume(creature != 0);
    return creature;
}

// From src/Animation/0x006C9E40_LookAt_AimInfo_AimInfo.cpp
// FUNCTION: 0x006C9E40
inline LookAt::AimInfo::~AimInfo()
{
    if (buffer != 0)
    {
        ::operator delete(buffer);
        buffer = 0;
    }
}

// From src/Animation/0x006C9E60_LookAt_Disable.cpp
// FUNCTION: 0x006C9E60
void LookAt::Disable()
{
    if (state != 0)
    {
        state = 2;
        dirty = 1;
    }
}

// FUNCTION: 0x006C9E80
void __cdecl Animation::InitializeLookAtThresholds(void)
{
    g_lookDistanceLimitsSquared[0] = 65505.0f;
    g_lookDistanceLimitsSquared[1] = 65505.0f;
    g_lookDistanceLimitsSquared[2] = 65505.0f;
    g_lookDistanceLimitsSquared[3] = 65505.0f;
    float a = CRules::GetGlobalFloat(9, 0x3fc13de1, 0.0f);
    g_lookDistanceLimitsSquared[2] = a * a;
    float b = CRules::GetGlobalFloat(10, 0x3fc13de1, 0.0f);
    g_lookDistanceLimitsSquared[3] = b * b;
}

// From src/Animation/0x006C9EF0_LookAt_StartPartClips.cpp
// FUNCTION: 0x006C9EF0
void LookAt::StartPartClips()
{
    eyesController.StartClips();
    headController.StartClips();
    bodyController.StartClips();
}

// FUNCTION: 0x006C9F10
void LookAt::SetTurnSpeedMultiplier(float multiplier)
{
    SetPartTurnSpeedMultiplier(eyesController, multiplier);
    SetPartTurnSpeedMultiplier(headController, multiplier);
    SetPartTurnSpeedMultiplier(bodyController, multiplier);
}

// From src/Animation/0x006C9F80_LookAt_InitState.cpp
// FUNCTION: 0x006C9F80
void LookAt::InitState()
{
    unsigned char one = 1;
    followEyes = one;
    followHead = one;
    followBody = 0;
    shotFollowEyes = one;
    shotFollowHead = one;
    shotFollowBody = 0;
    shotLoaded = 0;
    state = 0;
    hasTarget = 0;
    keepEyeOffsetRotation = 0;
    glanceCountdownMs = 0;
    enabled = one;
    dirty = one;
    targetSlots[0] = -1;
    targetSlots[1] = -1;
    targetSlots[2] = -1;
    targetSlots[3] = -1;
}

// FUNCTION: 0x006C9FE0
void LookAt::SetNeutralOffset(float yaw, float pitch)
{
    neutralOffset = Quaternion::FromYawPitchRoll(yaw, pitch, 0.0f);
    dirty = 1;
}

// From src/Animation/0x006CA040_LookAt_SetEyePlacement.cpp
// FUNCTION: 0x006CA040
void LookAt::SetEyePlacement(void *eyePosition, void *rotation, void *offset)
{
    if (eyePosition != 0)
    {
        *(__m128 *)&this->eyePosition = *(__m128 *)eyePosition;
    }
    if (rotation != 0)
    {
        eyeRotation.x = ((float *)rotation)[0];
        eyeRotation.y = ((float *)rotation)[1];
        eyeRotation.z = ((float *)rotation)[2];
        eyeRotation.w = ((float *)rotation)[3];
    }
    if (offset != 0)
    {
        eyeOffsetRotation.x = ((float *)offset)[0];
        eyeOffsetRotation.y = ((float *)offset)[1];
        eyeOffsetRotation.z = ((float *)offset)[2];
        eyeOffsetRotation.w = ((float *)offset)[3];
    }
    Quaternion product;
    Quaternion *p = Quaternion::Multiply(&product, eyeRotation, eyeOffsetRotation);
    float *src = (float *)p;
    float *dst = (float *)&eyeOrientation;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dirty = 1;
}

// FUNCTION: 0x006CA100
void LookAt::SetTargetPosition(unsigned char hasTarget, void *position)
{
    this->hasTarget = hasTarget;
    if (position != 0)
    {
        targetPosition.v = static_cast<const Math::Vector4f *>(position)->v;
    }
    dirty = 1;
}

// From src/Animation/0x006CA130_LookAt_ClearEyeOffsetRotation.cpp
// FUNCTION: 0x006CA130
void LookAt::ClearEyeOffsetRotation()
{
    SetEyePlacement(0, 0, (void *)Math::VectorUA4f::UnitW());
}

// FUNCTION: 0x006CA150
void LookAt::ApplyPart(PartLookAtController *p, unsigned char flag, float dt, float *q, bool force)
{
    // Pass the four rotation components together in the x86 argument slots.
    typedef void (PartLookAtController::*UpdatePart)(float, Quaternion, bool);
    const UpdatePart update = reinterpret_cast<UpdatePart>(&PartLookAtController::Update);
    if (flag != 0)
    {
        (p->*update)(dt, *(Quaternion *)q, force);
        Quaternion c;
        Quaternion product;
        *(Quaternion *)q = *Quaternion::Multiply(&product, *(Quaternion *)q, *p->rotation.Conjugate(&c));
    }
    else
    {
        float a = p->rotation.w;
        if (!((float)fabs(a) < 0.9999))
        {
            return;
        }
        (p->*update)(dt, *(const Quaternion *)Math::VectorUA4f::UnitW(), force);
        Quaternion c;
        Quaternion product;
        *(Quaternion *)q = *Quaternion::Multiply(&product, *(Quaternion *)q, *p->rotation.Conjugate(&c));
    }
}

__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}

// FUNCTION: 0x006CA250
void LookAt::RecomputeTargetRotation()
{
    if (state == 1)
    {
        if (hasTarget != 0)
        {
            struct RotationInputs
            {
                __declspec(align(16)) Quaternion rotation;
                __declspec(align(16)) Vector3 direction;
            } inputs;
            Quaternion &rotation = inputs.rotation;
            Vector3 &dir = inputs.direction;
            _mm_store_ps(&rotation.x, _mm_sub_ps(targetPosition.v, eyePosition.v));
            Vector3::Normalized(&dir, reinterpret_cast<const Vector3 *>(&rotation));
            new (&rotation)
                Quaternion(Quaternion::FromYawPitchRoll(Vector3::ToAngle(dir), Vector3::Elevation(&dir), 0.0f));
            {
                Quaternion product;
                Quaternion conjugate;
                targetRotation = *Quaternion::Multiply(&product, *eyeOrientation.Conjugate(&conjugate), rotation);
            }
            targetRotation.Normalize();
            float yaw2 = Quaternion::Yaw(&targetRotation);
            float pitch2 = Quaternion::Pitch(&targetRotation);
            targetRotation = Quaternion::FromYawPitchRoll(ClampLookAtAngle(yaw2, 90.0f, -90.0f),
                                                          ClampLookAtAngle(pitch2, 90.0f, -90.0f), 0.0f);
            dirty = 0;
            return;
        }
        targetRotation = neutralOffset;
        dirty = 0;
        return;
    }
    const Math::VectorUA4f *v = Math::VectorUA4f::UnitW();
    targetRotation.x = v->x;
    targetRotation.y = v->y;
    targetRotation.z = v->z;
    targetRotation.w = v->w;
    dirty = 0;
}

// FUNCTION: 0x006CA450
bool LookAt::GetModelEyePlacement(LookAt *cfg, void *model, Quaternion *outPos, Quaternion *outRot, Quaternion *outUp,
                                  AimInfo *aimInfo)
{
    if (aimInfo != 0)
    {
        const Math::Vector4f *position = static_cast<const Math::Vector4f *>(aimInfo->buffer);
        if (position != 0)
        {
            *reinterpret_cast<__m128 *>(outPos) = position->v;
            return true;
        }
    }

    GraphicsStructures::Object *object =
        static_cast<GraphicsStructures::Object *>(static_cast<Graphics::IBaseObject *>(model));
    if (object == 0)
    {
        return false;
    }

    Graphics::IAnimatableNode *hook = 0;
    bool eyeHook = false;
    if (aimInfo != 0)
    {
        hook = static_cast<Graphics::IAnimatableNode *>(
            static_cast<Graphics::IBaseObject *>(object)->FindCrustHookNode(aimInfo->targetHook));
    }
    if (hook == 0)
    {
        Graphics::IBaseObject *baseObject = object;
        hook = static_cast<Graphics::IAnimatableNode *>(baseObject->FindCrustHookNode(5));
        if (hook != 0)
        {
            eyeHook = true;
        }
        else
        {
            hook = static_cast<Graphics::IAnimatableNode *>(baseObject->FindCrustHookNode(6));
            if (hook == 0)
            {
                hook = static_cast<Graphics::IAnimatableNode *>(baseObject->FindCrustHookNode(1));
            }
        }
    }
    if (hook == 0)
    {
        return false;
    }

    Quaternion orientation = static_cast<Graphics::IRenderable *>(object)->GetOrientation();
    if (outRot != 0)
    {
        *outRot = orientation;
    }
    if (outPos != 0)
    {
        Quaternion position(0.0f, 0.0f, 0.0f, 1.0f);
        hook->GetWorldTranslation(&position.x);
        outPos->x = position.x;
        outPos->y = position.y;
        outPos->z = position.z;
    }
    if (outUp != 0)
    {
        if (eyeHook && cfg != 0)
        {
            const unsigned char *follow = cfg->shotLoaded ? &cfg->shotFollowEyes : &cfg->followEyes;
            if (follow[2] == 0 || !cfg->bodyController.hasClips)
            {
                Quaternion rotation(0.0f, 0.0f, 0.0f, 1.0f);
                hook->GetWorldRotation(&rotation.x);
                {
                    Quaternion product;
                    rotation = *Quaternion::Multiply(&product, rotation, s_modelEyeRotation);
                }
                {
                    Quaternion conjugate;
                    Quaternion product;
                    rotation =
                        *Quaternion::Multiply(&product, rotation, *cfg->headController.rotation.Conjugate(&conjugate));
                }
                {
                    Quaternion product;
                    Quaternion conjugate;
                    const Quaternion *up = Quaternion::Multiply(&product, *orientation.Conjugate(&conjugate), rotation);
                    reinterpret_cast<Math::VectorUA4f *>(outUp)->Math::VectorUA4f::VectorUA4f(
                        *reinterpret_cast<const Math::Vector4f *>(up));
                }
                return true;
            }
        }
        const Math::VectorUA4f *unit = Math::VectorUA4f::UnitW();
        outUp->x = unit->x;
        outUp->y = unit->y;
        outUp->z = unit->z;
        outUp->w = unit->w;
    }
    return true;
}

// FUNCTION: 0x006CA690
LookAt::LookAt(CCCreature *creature)
    : owner(creature), model(0), eyesController(GetPartConfig(0), GetEffectsHolder(creature)->GetAnimation()),
      headController(GetPartConfig(1), GetEffectsHolder(creature)->GetAnimation()),
      bodyController(GetPartConfig(2), GetEffectsHolder(creature)->GetAnimation())
{
    eyePosition.x = 0.0;
    eyePosition.y = 0.0;
    eyePosition.z = 0.0;
    eyeOrientation.x = 0.0;
    eyeOrientation.y = 0.0;
    eyeOrientation.z = 0.0;
    static_cast<volatile float &>(eyeOrientation.w) = 1.0;
    static_cast<volatile float &>(eyeRotation.w) = 1.0;
    eyeRotation.x = 0.0;
    eyeRotation.y = 0.0;
    eyeRotation.z = 0.0;
    eyeOffsetRotation.x = 0.0;
    eyeOffsetRotation.y = 0.0;
    eyeOffsetRotation.z = 0.0;
    static_cast<volatile float &>(eyeOffsetRotation.w) = 1.0;
    targetPosition.x = 0.0;
    targetPosition.y = 0.0;
    targetPosition.z = 0.0;
    neutralOffset.x = 0.0;
    neutralOffset.y = 0.0;
    neutralOffset.z = 0.0;
    static_cast<volatile float &>(neutralOffset.w) = 1.0;
    static_cast<volatile float &>(targetRotation.w) = 1.0;
    targetRotation.x = 0.0;
    targetRotation.y = 0.0;
    targetRotation.z = 0.0;
    InitState();
}

// FUNCTION: 0x006CA800
LookAt::LookAt(AnimBase *model)
    : owner(0), model(model), eyesController(GetPartConfig(0), model), headController(GetPartConfig(1), model),
      bodyController(GetPartConfig(2), model)
{
    float zero = 0.0f;
    float one = 1.0f;
    eyePosition.x = zero;
    eyePosition.y = zero;
    eyePosition.z = zero;
    eyeOrientation.x = zero;
    eyeOrientation.y = zero;
    eyeOrientation.z = zero;
    ((volatile float &)eyeOrientation.w) = one;
    ((volatile float &)eyeRotation.w) = one;
    eyeRotation.x = zero;
    eyeRotation.y = zero;
    eyeRotation.z = zero;
    eyeOffsetRotation.x = zero;
    eyeOffsetRotation.y = zero;
    eyeOffsetRotation.z = zero;
    ((volatile float &)eyeOffsetRotation.w) = one;
    targetPosition.x = zero;
    targetPosition.y = zero;
    targetPosition.z = zero;
    neutralOffset.x = zero;
    neutralOffset.y = zero;
    neutralOffset.z = zero;
    ((volatile float &)neutralOffset.w) = one;
    ((volatile float &)targetRotation.w) = one;
    targetRotation.x = zero;
    targetRotation.y = zero;
    targetRotation.z = zero;
    InitState();
}

// FUNCTION: 0x006CA950
void LookAt::SetTargetSlot(int objectId, int slot)
{
    int ownerId = owner->CGameObject_data.Get();
    if (objectId == ownerId)
    {
        targetSlots[slot] = -1;
        return;
    }
    targetSlots[slot] = objectId;
}

// FUNCTION: 0x006CA990
void LookAt::Apply(float dt, bool force)
{
    static unsigned char s_enabled = 1;
    if (state != 0 && s_enabled != 0)
    {
        if (dirty != 0)
        {
            RecomputeTargetRotation();
        }
        ApplyDegreeTuning();
        unsigned char *follow = &shotFollowEyes;
        if (shotLoaded == 0)
        {
            follow = &followEyes;
        }
        Quaternion q;
        q = targetRotation;
        ApplyPart(&bodyController, follow[2], dt, (float *)&q, force);
        ApplyPart(&headController, follow[1], dt, (float *)&q, force);
        ApplyPart(&eyesController, *follow, dt, (float *)&q, force);
        // The executable tests x three times while returning to neutral.
        if (state == 2 && 0.0001 > q.x && 0.0001 > q.x && 0.0001 > q.x && q.w < 1.0001 && 0.9999 < q.w)
        {
            state = 0;
            return;
        }
    }
}

// FUNCTION: 0x006CAAD0
unsigned char LookAt::GetModelEyePlacementThiscall(void *a1, void *a2, void *a3, void *a4, void *a5)
{
    int r = GetModelEyePlacement(this, a1, (Quaternion *)(a2), (Quaternion *)(a3), (Quaternion *)(a4),
                                 (LookAt::AimInfo *)(a5));
    return (unsigned char)r;
}

// From src/Animation/0x006CAB00_LookAt_Enable.cpp
// FUNCTION: 0x006CAB00
void LookAt::Enable()
{
    if (state != 1)
    {
        state = 1;
        dirty = 1;
        Apply(0.0f, false);
        eyesController.speed = -1.0f;
        headController.speed = -1.0f;
        bodyController.speed = -1.0f;
    }
}

// FUNCTION: 0x006CAB40
void LookAt::ResetToNeutralNoRestart()
{
    if (state != 0)
    {
        state = 2;
        dirty = 1;
    }
    Apply(9999.0f, false);
    state = 0;
    eyesController.speed = -1.0f;
    headController.speed = -1.0f;
    bodyController.speed = -1.0f;
}

// FUNCTION: 0x006CAB90
void LookAt::ResetToNeutral()
{
    int prev = state;
    if (prev != 0)
    {
        state = 2;
        dirty = 1;
    }
    Apply(9999.0f, false);
    eyesController.speed = -1.0f;
    state = 0;
    headController.speed = -1.0f;
    bodyController.speed = -1.0f;
    if (prev == 1)
    {
        Enable();
    }
}

// From src/Animation/0x006CABF0_LookAt_GetObjectEyePlacement.cpp
// FUNCTION: 0x006CABF0
void LookAt::GetObjectEyePlacement(CCObject *object, float *outPos, float *outRot, float *outUp, void *aimInfo)
{
    __declspec(align(16)) Vector3 v;
    if (GetModelEyePlacementThiscall(object->CCObject::GetCurrentModel(), outPos, outRot, outUp, aimInfo))
        return;
    if (outPos != 0)
    {
        *(__m128 *)outPos = object->position.v;
    }
    if (outRot != 0)
    {
        v.x = object->orientation.x;
        v.y = object->orientation.y;
        v.z = object->orientation.z;
        *reinterpret_cast<Quaternion *>(outRot) =
            Quaternion::FromYawPitchRoll(Vector3::ToAngle(v), Vector3::Elevation(&v), 0.0f);
    }
    if (outUp != 0)
    {
        const float *p = (const float *)Math::VectorUA4f::UnitW();
        outUp[0] = p[0];
        outUp[1] = p[1];
        outUp[2] = p[2];
        outUp[3] = p[3];
    }
}

// FUNCTION: 0x006CACD0
unsigned int LookAt::FillAttackTargetSlot(AimInfo *aimInfo)
{
    Math::Vector4f *position;
    const CProjectile *projectile;
    targetSlots[0] = owner->combatData->attackTargetId;
    projectile = g_clientExoApp->GetProjectileById(owner->GetProjectileQueue()->front());
    if (projectile != 0)
    {
        if (projectile->targetId != 0xffffffffu)
        {
            unsigned int hook = projectile->targetHook;
            aimInfo->targetHook = hook;
            targetSlots[0] = projectile->targetId;
            return hook;
        }
        position = new Math::Vector4f;
        if (position != 0)
        {
            position->x = projectile->destination.x;
            position->y = projectile->destination.y;
            position->z = projectile->destination.z;
        }
        else
        {
            position = 0;
        }
        aimInfo->buffer = position;
        return targetSlots[0] = owner->CGameObject_data.Get();
    }
    // The original falls through without a return value when no projectile is
    // found.
}

namespace Lod
{
unsigned char __cdecl IsModelLevelAtMost2OrNull(CCObject *object);

} // namespace Lod
unsigned int RandomBelow(unsigned int limit);

float RandomUnitFloat();

extern float g_lookDistanceLimitsSquared[4];

// SAMEUNIT 0x0045B080: Math::Vector4f::DistanceSquared's body, visible here as a COMDAT.
inline __declspec(noinline) float Math::Vector4f::DistanceSquared(const Vector4f *a, const Vector4f *b)
{
    __m128 va = _mm_load_ps(&a->x);
    __m128 vb = _mm_load_ps(&b->x);
    __m128 d = _mm_sub_ps(va, vb);
    __declspec(align(16)) float r[4];
    _mm_store_ps(r, d);
    float s = (r[1] * r[1] + r[0] * r[0]) + r[2] * r[2];
    return s;
}

// FUNCTION: 0x006CAD80
void LookAt::Update(float dt)
{
    static unsigned s_randomSeed;
    if (!enabled || (owner && owner->IsDead()))
        return;
    if (!Lod::IsModelLevelAtMost2OrNull(owner))
    {
        if (state != 1 || !hasTarget)
            return;
        SetTargetPosition(0, 0);
        Apply(9999.0f, false);
        return;
    }

    Math::Vector4f pos;
    struct __declspec(align(16))
    {
        Quaternion rot;
        Math::Vector4f target;
        Quaternion offset;
    } eyes;
    Quaternion &rot = eyes.rot;
    Math::Vector4f &target = eyes.target;
    Quaternion &offset = eyes.offset;
    bool found;
    found = false;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    if (state == 1)
    {
        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        rot.x = 0.0f;
        rot.y = 0.0f;
        rot.z = 0.0f;
        rot.w = 1.0f;
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        offset.w = 1.0f;
        Quaternion *off = keepEyeOffsetRotation ? 0 : &offset;
        GetObjectEyePlacement(owner, &pos.x, &rot.x, off ? &off->x : 0, 0);
        SetEyePlacement(&pos, &rot, off);

        Math::Vector4f forward;
        __declspec(align(16)) Vector3 tmp;
        {
            AxisVector3 axis = {0, 1, 0};
            Vector3 *direction = Quaternion::RotateVector(
                &tmp, Quaternion::Multiply(reinterpret_cast<Quaternion *>(&forward), rot, offset), (Vector3 *)&axis);
            forward.v = _mm_load_ps(&direction->x);
        }

        unsigned controlled = (unsigned)-1;
        if (g_clientExoApp->GetParty())
        {
            if (!g_clientExoApp)
                controlled = (unsigned)-1;
            else
                controlled = g_clientExoApp->GetControlledCreatureId();
        }
        if (controlled != owner->CGameObject_data.Get())
        {
            if (targetSlots[3] == -1 || targetSlots[3] == controlled)
            {
                if (glanceCountdownMs > 0)
                {
                    glanceCountdownMs -= (int)(dt * 1000.0);
                }
                else
                {
                    int roll = RandomBelow(100);
                    if ((targetSlots[3] == -1 && roll < (int)CRules::GetGlobalFloat(2, 0x3fc13de1, 0)) ||
                        (targetSlots[3] == controlled && roll < ((int)CRules::GetGlobalFloat(2, 0x3fc13de1, 0) >> 1)))
                    {
                        targetSlots[3] = controlled;
                    }
                    else
                    {
                        targetSlots[3] = -1;
                    }
                    glanceCountdownMs = RandomBelow((unsigned)CRules::GetGlobalFloat(1, 0x3fc13de1, 0) -
                                                    (unsigned)CRules::GetGlobalFloat(0, 0x3fc13de1, 0)) +
                                        (unsigned)CRules::GetGlobalFloat(0, 0x3fc13de1, 0);
                }
            }
        }
        else
        {
            targetSlots[3] = -1;
        }

        AimInfo aim = {0, 0};
        FillAttackTargetSlot(&aim);
        for (int slot = 0; slot < 4; ++slot)
        {
            if (targetSlots[slot] != -1)
            {
                CCObject *object = g_clientExoApp->GetObjectById(targetSlots[slot]);
                if (object && (!object->GetCreature() || !object->GetCreature()->stealthMode))
                {
                    GetObjectEyePlacement(object, &target.x, 0, 0, &aim);
                    if (Math::Vector4f::DistanceSquared((Math::Vector4f *)&pos, (Math::Vector4f *)&target) <
                        g_lookDistanceLimitsSquared[slot])
                    {
                        Math::Vector4f diff;
                        diff.v = _mm_sub_ps(target.v, pos.v);
                        Vector3::Normalized(&tmp, (Vector3 *)&diff);
                        if (Vector3::Dot3(&forward.x, &tmp.x) > 0.0f)
                        {
                            found = true;
                            break;
                        }
                    }
                }
            }
        }
    }

    if (!hasTarget && found)
    {
        unsigned seed = s_randomSeed * 0x343fd + 0x269ec3;
        s_randomSeed = seed;
        double hi = CRules::GetGlobalFloat(4, 0x3fc13de1, 0);
        double range = hi - CRules::GetGlobalFloat(3, 0x3fc13de1, 0);
        float random = (float)(int)((seed >> 16) & 0x7fff) * 3.0518509447574615e-05;
        double scaled = range * random;
        SetTurnSpeedMultiplier((float)(CRules::GetGlobalFloat(3, 0x3fc13de1, 0) + scaled));
    }
    else if (hasTarget && !found)
    {
        double hi = CRules::GetGlobalFloat(6, 0x3fc13de1, 0);
        double range = hi - CRules::GetGlobalFloat(5, 0x3fc13de1, 0);
        double scaled = RandomUnitFloat() * range;
        SetTurnSpeedMultiplier((float)(CRules::GetGlobalFloat(5, 0x3fc13de1, 0) + scaled));
    }
    SetTargetPosition(found, &target);
    Apply(dt, false);
}

// FUNCTION: 0x007F5C40
void LookAt::PartConfig::Load(C2DASource *gdaTable, unsigned int rowId)
{
    gdaTable->GetIntByRowId(rowId, 0xe7e6a1ac, &centreRow);
    gdaTable->GetIntByRowId(rowId, 0xbdcc8db6, &upRow);
    gdaTable->GetIntByRowId(rowId, 0x351a7c8, &downRow);
    float *p0 = &minSpeed;
    gdaTable->GetFloatByRowId(rowId, 0xdb26d384, p0);
    float *p1 = &maxSpeed;
    gdaTable->GetFloatByRowId(rowId, 0xb5a85ae, p1);
    float *p2 = &slowCos;
    gdaTable->GetFloatByRowId(rowId, 0xd7c2bef0, p2);
    float *p3 = &fastCos;
    gdaTable->GetFloatByRowId(rowId, 0x2f08bee7, p3);
    float *p4 = &maxAllowedYaw;
    gdaTable->GetFloatByRowId(rowId, 0x7e06fd39, p4);
    float *p5 = &maxAllowedPitch;
    gdaTable->GetFloatByRowId(rowId, 0xdd4f889a, p5);
    float *p6 = &minAnimYaw;
    gdaTable->GetFloatByRowId(rowId, 0x926b199e, p6);
    float *p7 = &maxAnimYaw;
    gdaTable->GetFloatByRowId(rowId, 0xa4877bf, p7);
    float *p8 = &minAnimPitch;
    gdaTable->GetFloatByRowId(rowId, 0xdaf76ae3, p8);
    float *p9 = &maxAnimPitch;
    gdaTable->GetFloatByRowId(rowId, 0xc04d2885, p9);

    const double k = 0.017453279346227646;
    *p0 = (float)(*p0 * k);
    *p1 = (float)(*p1 * k);
    float y = (float)(*p4 * k);
    *p4 = y;
    float p = (float)(*p5 * k);
    *p5 = p;
    float ymin = (float)(*p6 * k);
    *p6 = ymin;
    float ymax = (float)(*p7 * k);
    *p7 = ymax;
    float pmin = (float)(*p8 * k);
    *p8 = pmin;
    float pmax = (float)(*p9 * k);
    *p9 = pmax;
    *p2 = (float)cos((float)((float)(*p2 * k) * 0.5));
    *p3 = (float)cos((float)((float)(*p3 * k) * 0.5));
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
    *p4 = MIN(MAX(y, 0.0f), ymax);
    *p4 = MIN(MAX(*p4, 0.0f), -ymin);
    *p5 = MIN(MAX(p, 0.0f), pmax);
    *p5 = MIN(MAX(*p5, 0.0f), -pmin);
#undef MAX
#undef MIN
}

// From src/Animation/0x007F5FB0_LookAt_ApplyDegreeTuning.cpp
// FUNCTION: 0x007F5FB0
void __cdecl LookAt::ApplyDegreeTuning()
{
    if (LookAt::s_degreeTuningEnabled != 0)
    {
        LookAt::s_partConfigs[0].minSpeed = LookAt::s_limitsRadians[0] * 0.017453279346227646;
        LookAt::s_partConfigs[0].maxSpeed = LookAt::s_limitsRadians[1] * 0.017453279346227646;
        LookAt::s_partConfigs[0].slowCos = cos((float)(LookAt::s_limitsRadians[2] * 0.017453279346227646 * 0.5));
        LookAt::s_partConfigs[0].fastCos = cos((float)(LookAt::s_limitsRadians[3] * 0.017453279346227646 * 0.5));
        LookAt::s_partConfigs[0].maxAllowedYaw = LookAt::s_limitsRadians[4] * 0.017453279346227646;
        LookAt::s_partConfigs[0].maxAllowedPitch = LookAt::s_limitsRadians[5] * 0.017453279346227646;
        LookAt::s_partConfigs[1].minSpeed = LookAt::s_limitsRadians[6] * 0.017453279346227646;
        LookAt::s_partConfigs[1].maxSpeed = LookAt::s_limitsRadians[7] * 0.017453279346227646;
        LookAt::s_partConfigs[1].slowCos = cos((float)(LookAt::s_limitsRadians[8] * 0.017453279346227646 * 0.5));
        LookAt::s_partConfigs[1].fastCos = cos((float)(LookAt::s_limitsRadians[9] * 0.017453279346227646 * 0.5));
        LookAt::s_partConfigs[1].maxAllowedYaw = LookAt::s_limitsRadians[10] * 0.017453279346227646;
        LookAt::s_partConfigs[1].maxAllowedPitch = LookAt::s_limitsRadians[11] * 0.017453279346227646;
        LookAt::s_partConfigs[2].minSpeed = LookAt::s_limitsRadians[12] * 0.017453279346227646;
        LookAt::s_partConfigs[2].maxSpeed = LookAt::s_limitsRadians[13] * 0.017453279346227646;
        LookAt::s_partConfigs[2].slowCos = cos((float)(LookAt::s_limitsRadians[14] * 0.017453279346227646 * 0.5));
        LookAt::s_partConfigs[2].fastCos = cos((float)(LookAt::s_limitsRadians[15] * 0.017453279346227646 * 0.5));
        LookAt::s_partConfigs[2].maxAllowedYaw = LookAt::s_limitsRadians[16] * 0.017453279346227646;
        LookAt::s_partConfigs[2].maxAllowedPitch = LookAt::s_limitsRadians[17] * 0.017453279346227646;
    }
}

// From src/Animation/0x007F6170_LookAt_ComputeLimitsInDegrees.cpp
// FUNCTION: 0x007F6170
void __cdecl LookAt::ComputeLimitsInDegrees()
{
    float t;
    LookAt::s_limitsRadians[0] = (float)(LookAt::s_partConfigs[0].minSpeed * 57.29582595825195);
    LookAt::s_limitsRadians[1] = (float)(LookAt::s_partConfigs[0].maxSpeed * 57.29582595825195);
    t = (float)acos((double)LookAt::s_partConfigs[0].slowCos);
    LookAt::s_limitsRadians[2] = (float)(t * 57.29582595825195 * 2.0);
    t = (float)acos((double)LookAt::s_partConfigs[0].fastCos);
    LookAt::s_limitsRadians[3] = (float)(t * 57.29582595825195 * 2.0);
    LookAt::s_limitsRadians[4] = (float)(LookAt::s_partConfigs[0].maxAllowedYaw * 57.29582595825195);
    LookAt::s_limitsRadians[5] = (float)(LookAt::s_partConfigs[0].maxAllowedPitch * 57.29582595825195);
    LookAt::s_limitsRadians[6] = (float)(LookAt::s_partConfigs[1].minSpeed * 57.29582595825195);
    LookAt::s_limitsRadians[7] = (float)(LookAt::s_partConfigs[1].maxSpeed * 57.29582595825195);
    t = (float)acos((double)LookAt::s_partConfigs[1].slowCos);
    LookAt::s_limitsRadians[8] = (float)(t * 57.29582595825195 * 2.0);
    t = (float)acos((double)LookAt::s_partConfigs[1].fastCos);
    LookAt::s_limitsRadians[9] = (float)(t * 57.29582595825195 * 2.0);
    LookAt::s_limitsRadians[10] = (float)(LookAt::s_partConfigs[1].maxAllowedYaw * 57.29582595825195);
    LookAt::s_limitsRadians[11] = (float)(LookAt::s_partConfigs[1].maxAllowedPitch * 57.29582595825195);
    LookAt::s_limitsRadians[12] = (float)(LookAt::s_partConfigs[2].minSpeed * 57.29582595825195);
    LookAt::s_limitsRadians[13] = (float)(LookAt::s_partConfigs[2].maxSpeed * 57.29582595825195);
    t = (float)acos((double)LookAt::s_partConfigs[2].slowCos);
    LookAt::s_limitsRadians[14] = (float)(t * 57.29582595825195 * 2.0);
    t = (float)acos((double)LookAt::s_partConfigs[2].fastCos);
    LookAt::s_limitsRadians[15] = (float)(t * 57.29582595825195 * 2.0);
    LookAt::s_limitsRadians[16] = (float)(LookAt::s_partConfigs[2].maxAllowedYaw * 57.29582595825195);
    LookAt::s_limitsRadians[17] = (float)(LookAt::s_partConfigs[2].maxAllowedPitch * 57.29582595825195);
}

// From src/Animation/0x007F62F0_LookAt_EnsureConfigsLoaded.cpp
// FUNCTION: 0x007F62F0
void LookAt::EnsureConfigsLoaded()
{
    if (s_configsLoaded == 0)
    {
        C2DASource *gdaTable = reinterpret_cast<C2DASource *>(g_rules->gdaStore->FindTable(0xe5));
        if (gdaTable != 0)
        {
            unsigned int rowId = 0;
            PartConfig *cfg = s_partConfigs;
            int remaining = 3;
            do
            {
                cfg->Load(gdaTable, rowId);
                rowId = rowId + 1;
                cfg = cfg + 1;
                remaining = remaining - 1;
            } while (remaining != 0);
            s_configsLoaded = 1;
        }
        ComputeLimitsInDegrees();
        return;
    }
}

// From src/Animation/0x007F6350_LookAt_GetPartConfig.cpp
// FUNCTION: 0x007F6350
LookAt::PartConfig *__cdecl LookAt::GetPartConfig(int row)
{
    EnsureConfigsLoaded();
    return &s_partConfigs[0] + row;
}

unsigned char LookAt::s_configsLoaded;

unsigned char LookAt::s_degreeTuningEnabled;

#pragma bss_seg(push, ".bss$lim")
float LookAt::s_limitsRadians[18];

#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$prt")
// FUNCTION: 0x00AD3590 `dynamic initializer for 'LookAt::s_partConfigs''
LookAt::PartConfig LookAt::s_partConfigs[3];

#pragma bss_seg(pop)
#pragma bss_seg(push, ".bss$eye")
Quaternion LookAt::s_modelEyeRotation = Quaternion::FromYawPitchRoll(-180.0f, 0.0f, -90.0f);

#pragma bss_seg(pop)
