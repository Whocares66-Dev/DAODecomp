// The original translation unit of the object 0x007C1550..0x007C1F10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "CAppearance.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "AnimModelLods.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Math/Math.h"

extern CRules *g_rules;

static inline const ECBase::ECString *AddressOf(const ECBase::ECString &s)
{
    return &s;
}

static inline GraphicsStructures::Object *GraphicsObjectOf(CCCreature *creature)
{
    Graphics::IBaseObject *model = creature->GetAnimation()->modelLods->currentModel;
    return static_cast<GraphicsStructures::Object *>(model);
}

static inline RootMotion *GetRootMotion(AnimBase *anim)
{
    return &anim->rootMotion;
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
    float difference = s_dwarfOffset - 1.0;
    difference = fabs(difference);
    if (difference < Math::EPSILON)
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
        CAppearance *appearance = creature->appearance;
        C2DASource *table = store->FindTable(tableId);
        if (table != 0 && appearance != 0 && appearance->appearanceType == 3)
        {
            float value = 1.0f;
            if (table->GetFloatByRowId(rowId, 0xe639a8c5, &value) && value > Math::EPSILON)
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
    static float s_maxRate = 99.0f;
    float absRate = fabs(rate);
    if (absRate > Math::EPSILON)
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
                Math::Vector4f *orientation = &owner->orientation;
                Math::Vector4f *position = &owner->position;
                RootMotion *motion = GetRootMotion(owner->GetAnimation());
                motion->Rebase(position, orientation);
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
            RootMotion *motion = GetRootMotion(owner->GetAnimation());
            motion->hasTargetPosition = 0;
            motion->hasTargetYaw = 0;
            motion->runWithoutClip = 0;
        }
    }
}

// From src/Animation/0x007C17C0_SyncAlign_UpdateRecord.cpp
// FUNCTION: 0x007C17C0
void SyncAlign::UpdateRecord()
{
    if (record != 0 && record->partner != 0)
    {
        record->partnerNode = record->partner->GetAnimation()->modelLods->currentModel->FindCrustHookNode(3);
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
    Math::Vector4f::SubHomogeneous(&diff, goalPos, pos);
    Quaternion nextRotation(*goalRot);
    float length = Math::HomogeneousLength(&diff.x);
    unsigned char done = 1;
    float step = 0.0f;
    if (length > 0.1f)
    {
        step = speed * dt < length ? speed * dt : length;
        float fraction = 1.0f < step / length ? 1.0f : step / length;
        Quaternion tmp;
        nextRotation = *Quaternion::Slerp(&tmp, rot, goalRot, fraction);
        done = 0;
    }
    const float *n = Math::Vector4f::NormalizedXYZ(&normalized.x, &diff.x);
    Math::Vector4f norm;
    norm.x = n[0];
    norm.y = n[1];
    norm.z = n[2];
    norm.w = n[3];
    Math::Vector4f scale(step, step, step, 1.0f);
    norm.v = _mm_mul_ps(norm.v, scale.v);
    Math::Vector4f tmp;
    *outPos = *Math::Vector4f::AddHomogeneous(&tmp, pos, &norm);
    *outRot = nextRotation;
    return done;
}

// From src/Animation/0x007C1A30_SyncAlign_ReverseIfPositive.cpp
// FUNCTION: 0x007C1A30
void SyncAlign::ReverseIfPositive()
{
    static const float s_reverseRate = -10.0f;
    SyncRecord *rec = record;
    if (rec != 0 && rec->rate > Math::EPSILON)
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
        CCCreature *follower = g_clientExoApp->GetCreatureById(followerId);
        if (follower != 0 && follower->syncAlign.record != 0 && follower->syncAlign.record->partner == owner)
        {
            follower->syncAlign.UpdateRecord();
        }
    }
    UpdateRecord();
}

// From src/Animation/0x007C1AA0_SyncAlign_AreBothRatesStopped.cpp
// FUNCTION: 0x007C1AA0
bool SyncAlign::AreBothRatesStopped()
{
    bool recordStopped = true;
    if (record != 0)
    {
        recordStopped = record->rate <= Math::EPSILON;
    }
    bool partnerStopped = true;
    CCCreature *follower = g_clientExoApp->GetCreatureById(followerId);
    if (follower != 0)
    {
        SyncRecord *rec = follower->syncAlign.record;
        if (rec != 0 && rec->partner == owner)
        {
            partnerStopped = rec->rate <= Math::EPSILON;
        }
    }
    return recordStopped && partnerStopped;
}

// From src/Animation/0x007C1B20_SyncAlign_AttachRecord.cpp
// FUNCTION: 0x007C1B20
void SyncAlign::AttachRecord(unsigned char useNodes)
{
    SyncRecord *rec = GetRecord();
    CCCreature *partner = g_clientExoApp->GetCreatureById(partnerId);
    rec->partner = partner;
    rec->partnerNode = 0;
    rec->atGoal = 0;
    if (partner != 0)
    {
        rec->useNodes = useNodes;
        partner->syncAlign.followerId = owner->CGameObject_data.Get();
        UpdateRecord();
    }
}

// From src/Animation/0x007C1B70_SyncAlign_AdjustRootMotion.cpp
// FUNCTION: 0x007C1B70
void SyncAlign::AdjustRootMotion(float dt, Math::Vector4f *position, Quaternion *rotation, Math::Vector4f *outPosition,
                                 Quaternion *outRotation)
{
    record->partnerNode = record->partner->GetAnimation()->modelLods->currentModel->FindCrustHookNode(3);

    Quaternion goalRot(0.0f, 0.0f, 0.0f, 1.0f);
    if (!record->useNodes)
    {
        const Math::Vector4f &orientation = record->partner->orientation;
        Math::Vector4f forward(orientation.x, orientation.y, orientation.z);
        Math::Vector4f facing(-forward.x, -forward.y, -forward.z);
        goalRot = Quaternion::FromYawPitchRoll(Vector3::ToAngle(facing), 0.0f, 0.0f);
    }
    else
    {
        Quaternion partnerRotation(0.0f, 0.0f, 0.0f, 1.0f);
        record->partnerNode->GetWorldRotation(&partnerRotation.x);
        Quaternion rootRotation(0.0f, 0.0f, 0.0f, 1.0f);
        record->ownRootNode->GetWorldRotation(&rootRotation.x);

        float ownYaw = Quaternion::Yaw(&rootRotation);
        float delta = ownYaw - Quaternion::Yaw(rotation);
        float yaw = Quaternion::Yaw(&partnerRotation) - delta;
        goalRot = Quaternion::FromYawPitchRoll(yaw, 0.0f, 0.0f);
    }

    // The position calculation reuses the stack slots of the rotations above.
    Math::Vector4f goalPos(0.0f, 0.0f, 0.0f, 1.0f);
    {
        Math::Vector4f partnerPos(0.0f, 0.0f, 0.0f, 1.0f);
        record->partnerNode->GetWorldTranslation(&partnerPos.x);
        Math::Vector4f rootPos(0.0f, 0.0f, 0.0f, 1.0f);
        record->ownRootNode->GetWorldTranslation(&rootPos.x);

        Math::Vector4f difference;
        Math::Vector4f::SubHomogeneous(&difference, &rootPos, position);
        float offset = record->dwarfOffset;
        Math::Vector4f rootOffset(difference);

        {
            Math::Vector4f scale(offset, offset, offset, 1.0f);
            rootOffset.v = _mm_mul_ps(rootOffset.v, scale.v);
            goalPos = *Math::Vector4f::SubHomogeneous(&scale, &partnerPos, &rootOffset);
        }
    }

    if (record->atGoal)
    {
        *outPosition = goalPos;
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
        CCCreature *follower = g_clientExoApp->GetCreatureById(followerId);
        if (follower != 0)
        {
            SyncRecord *rec = follower->syncAlign.record;
            if (rec != 0 && rec->partner == owner)
            {
                follower->syncAlign.SetRate(0.0f);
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
        delete record;
        record = 0;
    }
}
