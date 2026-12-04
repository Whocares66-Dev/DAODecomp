#include <math.h>
#include <xmmintrin.h>
#include "SyncAlign.h"

__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}
#include "CCCreature.h"
#include "CAppearance.h"
#include "CClientExoApp.h"
#include "AnimBase.h"
#include "AnimModelLods.h"
#include "CRules.h"
#include "GraphicsStructures/Object.h"
#include "Graphics/IBaseObject.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/ObjectNode.h"

extern CRules *g_rules;

namespace Math
{
float __cdecl HomogeneousLength(float *);
}

static __forceinline const ECBase::ECString *AddressOf(const ECBase::ECString &s)
{
    return &s;
}

static __forceinline GraphicsStructures::Object *GraphicsObjectOf(CCCreature *creature)
{
    Graphics::IBaseObject *c = creature->GetAnimation()->modelLods->currentModel;
    return c != 0 ? (GraphicsStructures::Object *)((char *)c - 8) : 0;
}

static __forceinline RootMotion *GetRootMotion(AnimBase *anim)
{
    return &anim->rootMotion;
}

static __forceinline void RebaseRootMotion(CCCreature *creature, Math::Vector4f *a, Math::Vector4f *b)
{
    GetRootMotion(creature->GetAnimation())->Rebase(a, b);
}

static __forceinline void CopyVector(Math::Vector4f &dst, const Math::Vector4f &src)
{
    if (&dst != &src)
        dst = src;
}

static __forceinline void SetIdentity(Math::Vector4f &value)
{
    value.x = 0.0f;
    value.y = 0.0f;
    value.z = 0.0f;
    value.w = 1.0f;
}

namespace ECMemory
{
void Free(void *p);
}

// From src/Animation/0x0069F810_SyncAlign_IsRatePositive.cpp
// FUNCTION: 0x0069F810
bool SyncAlign::IsRatePositive()
{
    if (record != 0)
    {
        return record->rate > 9.999999974752427e-07f ? 1 : 0;
    }
    return false;
}

// From src/Animation/0x0069F840_SyncAlign_IsRateNegative.cpp
// FUNCTION: 0x0069F840
bool SyncAlign::IsRateNegative()
{
    if (record != 0)
    {
        return record->rate < -9.999999974752427e-07f ? 1 : 0;
    }
    return false;
}

// From src/Animation/0x007C1550_SyncAlign_SyncAlign.cpp
// FUNCTION: 0x007C1550
SyncAlign::SyncAlign(CCCreature *owner)
{
    partnerId = -1;
    followerId = -1;
    this->owner = owner;
    record = 0;
}

// From src/Animation/0x007C1570_SyncAlign_GetRecord.cpp
// FUNCTION: 0x007C1570
SyncRecord *SyncAlign::GetRecord()
{
    if (record == 0)
    {
        record = new SyncRecord;
    }
    return record;
}

// From src/Animation/0x007C15C0_SyncAlign_SetDwarfOffset.cpp
// FUNCTION: 0x007C15C0
void SyncAlign::SetDwarfOffset(float value)
{
    SyncRecord *rec = GetRecord();
    float d = s_dwarfOffset - 1.0;
    d = fabs(d);
    if (d < 9.999999974752427e-07f)
    {
        rec->dwarfOffset = value;
    }
    else
    {
        rec->dwarfOffset = s_dwarfOffset;
    }
}

// From src/Animation/0x007C1600_SyncAlign_SetDwarfOffsetFromTable.cpp
// FUNCTION: 0x007C1600
void SyncAlign::SetDwarfOffsetFromTable(unsigned int tableId, int rowId, unsigned int creatureId)
{
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        GdaStore *store = g_rules->gdaStore;
        CAppearance *obj = creature->appearance;
        C2DASource *table = store->FindTable(tableId);
        if (table != 0 && obj != 0 && obj->appearanceType == 3)
        {
            float value = 1.0f;
            if (table->GetFloatByRowId(rowId, 0xe639a8c5, &value) && value > 9.999999974752427e-07f)
            {
                SetDwarfOffset(value);
            }
        }
    }
}

// From src/Animation/0x007C1690_SyncAlign_SetRate.cpp
// FUNCTION: 0x007C1690
void SyncAlign::SetRate(float rate)
{
    static volatile float s_maxRate = 99.0f;
    float absRate = fabs(rate);
    if (absRate > 9.999999974752427e-07f)
    {
        SyncRecord *rec = GetRecord();
        if (rec->partner != 0 && rec->partnerNode != 0 && rec->ownRootNode != 0)
        {
            if (s_maxRate < rate)
            {
                rec->atGoal = 1;
                rec->rate = rate;
                return;
            }
            if (rate < 0.0f)
            {
                rec->atGoal = 0;
                RebaseRootMotion(owner, &owner->position, &owner->orientation);
                rec->rate = rate;
                return;
            }
            rec->rate = rate;
            return;
        }
        rec->rate = 0.0f;
        return;
    }
    if (record != 0)
    {
        float absOld = fabs(record->rate);
        if (absOld > 0.0f)
        {
            if (record->partner != 0)
            {
                record->partner->syncAlign.followerId = -1;
                record->partner = 0;
            }
            record->partnerNode = 0;
            record->ownRootNode = 0;
            record->atGoal = 0;
            record->rate = 0.0f;
            RootMotion *rm = &owner->GetAnimation()->rootMotion;
            rm->hasTargetPosition = 0;
            rm->hasTargetYaw = 0;
            rm->runWithoutClip = 0;
        }
    }
}

// From src/Animation/0x007C17C0_SyncAlign_UpdateRecord.cpp
// FUNCTION: 0x007C17C0
void SyncAlign::UpdateRecord()
{
    if (record != 0 && record->partner != 0)
    {
        record->partnerNode =
            (Graphics::IAnimatableNode *)record->partner->GetAnimation()->modelLods->currentModel->FindCrustHookNode(3);
        record->ownRootNode = GraphicsObjectOf(owner)->FindRootNodeByName(AddressOf("root"));
    }
}

// From src/Animation/0x007C1880_SyncAlign_StepToGoal.cpp
// FUNCTION: 0x007C1880
unsigned char SyncAlign::StepToGoal(float dt, Math::Vector4f *pos, Quaternion *rot, Math::Vector4f *goalPos,
                                    Quaternion *goalRot, float rateScale, Math::Vector4f *outPos, Quaternion *outRot)
{
    float speed = record->rate * rateScale;
    Math::Vector4f diff, normalized;
    Quaternion r;
    Math::Vector4f::SubHomogeneous(&diff, goalPos, pos);
    r.x = goalRot->x;
    r.y = goalRot->y;
    r.z = goalRot->z;
    r.w = goalRot->w;
    float length = Math::HomogeneousLength(&diff.x);
    unsigned char done = 1;
    float step = 0;
    if (0.10000000149011612 < length)
    {
        step = speed * dt < length ? speed * dt : length;
        float t = 1.0f < step / length ? 1.0f : step / length;
        Quaternion tmp;
        Quaternion *q = Quaternion::Slerp(&tmp, (const Quaternion *)rot, (const Quaternion *)goalRot, t);
        r.x = q->x;
        r.y = q->y;
        done = 0;
        r.z = q->z;
        r.w = q->w;
    }
    float *n = Math::Vector4f::NormalizedXYZ(&normalized.x, &diff.x);
    Math::Vector4f norm;
    norm.x = n[0];
    norm.y = n[1];
    norm.z = n[2];
    norm.w = n[3];
    Math::Vector4f scale;
    scale.x = step;
    scale.y = step;
    scale.z = step;
    scale.w = 1.0f;
    norm.v = _mm_mul_ps(norm.v, scale.v);
    Math::Vector4f tmp;
    Math::Vector4f *p = Math::Vector4f::AddHomogeneous(&tmp, pos, &norm);
    if (outPos != p)
        *outPos = *p;
    outRot->x = r.x;
    outRot->y = r.y;
    outRot->z = r.z;
    outRot->w = r.w;
    return done;
}

// From src/Animation/0x007C1A30_SyncAlign_ReverseIfPositive.cpp
// FUNCTION: 0x007C1A30
void SyncAlign::ReverseIfPositive()
{
    static const float s_reverseRate = -10.0f;
    SyncRecord *rec = record;
    if (rec != 0 && rec->rate > 9.999999974752427e-07f)
    {
        SetRate(s_reverseRate);
    }
}

// From src/Animation/0x007C1A60_SyncAlign_RefreshWithPartner.cpp
// FUNCTION: 0x007C1A60
void SyncAlign::RefreshWithPartner()
{
    if (followerId != -1)
    {
        CCCreature *c = g_clientExoApp->GetCreatureById(followerId);
        if (c != 0 && c->syncAlign.record != 0 && c->syncAlign.record->partner == owner)
        {
            c->syncAlign.UpdateRecord();
        }
    }
    UpdateRecord();
}

// From src/Animation/0x007C1AA0_SyncAlign_AreBothRatesStopped.cpp
// FUNCTION: 0x007C1AA0
int SyncAlign::AreBothRatesStopped()
{
    bool recordStopped = true;
    if (record != 0)
    {
        recordStopped = record->rate <= 9.999999974752427e-07f ? true : false;
    }
    bool partnerStopped = true;
    CCCreature *c = g_clientExoApp->GetCreatureById(followerId);
    if (c != 0)
    {
        SyncRecord *r = c->syncAlign.record;
        if (r != 0 && r->partner == owner)
        {
            partnerStopped = r->rate <= 9.999999974752427e-07f ? true : false;
        }
    }
    if (recordStopped && partnerStopped)
    {
        return true;
    }
    return false;
}

// From src/Animation/0x007C1B20_SyncAlign_AttachRecord.cpp
// FUNCTION: 0x007C1B20
void SyncAlign::AttachRecord(unsigned char flag)
{
    SyncRecord *piVar1 = GetRecord();
    int iVar2 = (int)g_clientExoApp->GetCreatureById(partnerId);
    piVar1->partner = (CCCreature *)iVar2;
    piVar1->partnerNode = 0;
    piVar1->atGoal = 0;
    if (iVar2 != 0)
    {
        piVar1->useNodes = flag;
        int v = owner->CGameObject_data.Get();
        ((CCCreature *)iVar2)->syncAlign.followerId = v;
        UpdateRecord();
    }
}

// From src/Animation/0x007C1B70_SyncAlign_AdjustRootMotion.cpp
// FUNCTION: 0x007C1B70
void SyncAlign::AdjustRootMotion(float dt, Math::Vector4f *pos, Quaternion *inputRotation, Math::Vector4f *outPos,
                                 Quaternion *outputRotation)
{
    Quaternion *outRotation = outputRotation;
    Quaternion *rotation = inputRotation;
    Math::Vector4f *position = pos;
    Math::Vector4f *outPosition = outPos;
    record->partnerNode =
        (Graphics::IAnimatableNode *)record->partner->GetAnimation()->modelLods->currentModel->FindCrustHookNode(3);

    __declspec(align(16)) Math::Vector4f work;
    __declspec(align(16)) Math::Vector4f nodeTransform;
    Math::Vector4f difference;
    Math::Vector4f partnerPos;
    Quaternion goalRot(0.0f, 0.0f, 0.0f, 1.0f);
    SyncRecord *rec = record;

    if (!rec->useNodes)
    {
        // unk130 (SyncAlign.h, outside group 0) is read here as a Vector3; its
        // declared type is not settled yet.
        const Vector3 &forward = *(const Vector3 *)&rec->partner->orientation;
        work.x = forward.x;
        work.y = forward.y;
        work.z = forward.z;
        difference.x = -work.x;
        difference.y = -work.y;
        difference.z = -work.z;
        goalRot = *new (reinterpret_cast<Quaternion *>(&partnerPos)) Quaternion(
            Quaternion::FromYawPitchRoll(Vector3::ToAngle(reinterpret_cast<const Vector3 &>(difference)), 0.0f, 0.0f));
    }
    else
    {
        SetIdentity(nodeTransform);
        record->partnerNode->GetWorldRotation(&nodeTransform.x);
        SetIdentity(work);
        record->ownRootNode->GetWorldRotation(&work.x);

        float ownYaw = Quaternion::Yaw(reinterpret_cast<Quaternion *>(&work));
        float delta = static_cast<double>(ownYaw) - Quaternion::Yaw(rotation);
        float yaw = Quaternion::Yaw(reinterpret_cast<Quaternion *>(&nodeTransform)) - delta;
        goalRot = *new (reinterpret_cast<Quaternion *>(&difference))
                      Quaternion(Quaternion::FromYawPitchRoll(yaw, 0.0f, 0.0f));
    }

    Math::Vector4f goalPos;
    SetIdentity(goalPos);
    SetIdentity(partnerPos);
    record->partnerNode->GetWorldTranslation(&partnerPos.x);
    SetIdentity(nodeTransform);
    record->ownRootNode->GetWorldTranslation(&nodeTransform.x);

    Math::Vector4f::SubHomogeneous(&difference, &nodeTransform, position);
    float offset = record->dwarfOffset;
    work.x = difference.x;
    work.y = difference.y;
    work.z = difference.z;
    work.w = difference.w;

    {
        __declspec(align(16)) Math::Vector4f scale;
        scale.x = offset;
        scale.y = offset;
        scale.z = offset;
        scale.w = 1.0f;
        work.v = _mm_mul_ps(work.v, scale.v);
        CopyVector(goalPos, *Math::Vector4f::SubHomogeneous(&scale, &partnerPos, &work));
    }

    if (record->atGoal)
    {
        CopyVector(*outPosition, goalPos);
        *outRotation = goalRot;
        return;
    }
    record->atGoal = StepToGoal(dt, position, rotation, &goalPos, &goalRot, 1.0f, outPosition, outRotation);
}

// From src/Animation/0x007C1EA0_SyncAlign_StopPartnerRate.cpp
// FUNCTION: 0x007C1EA0
void SyncAlign::StopPartnerRate()
{
    if (followerId != -1)
    {
        CCCreature *c = g_clientExoApp->GetCreatureById(followerId);
        if (c != 0)
        {
            SyncRecord *p = c->syncAlign.record;
            if (p != 0 && p->partner == owner)
            {
                c->syncAlign.SetRate(0.0f);
            }
        }
    }
}

// From src/Animation/0x007C1EE0_SyncAlign_SyncAlign.cpp
// FUNCTION: 0x007C1EE0
SyncAlign::~SyncAlign()
{
    StopPartnerRate();
    if (record != 0)
    {
        ECMemory::Free(record);
        record = 0;
    }
}

float SyncAlign::s_dwarfOffset = 1.0f;
