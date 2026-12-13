#include "PCH/AnimationPCH.h"
#include <limits>
#include <math.h>
#include "MovementAnimController.h"
#include "GdaTables.h"
#include "Math/Matrix4x4fArray.h"

// out of line in the exe (0x004C3F90)
extern template void ECBase::PoolString::resize(ECBase::PoolString::size_type);

static __forceinline void SetBlankAnimation(MovementAnimController *self, int animId, float blend,
                                            const ECBase::ECString &name, const ECBase::ECString &treeName)
{
    self->data.animBase->SetCurrentAnimation(animId, 1.0f, blend, 0.0f, &name, &treeName, true);
}

static inline void SetBlankAnimation(MovementAnimController *self, int animId, const ECBase::ECString &name,
                                     const ECBase::ECString &treeName)
{
    self->data.animBase->SetCurrentAnimation(animId, 1.0f, self->data.blend, 0.0f, &name, &treeName, true);
}

inline bool TestFlag(unsigned flags, unsigned bit)
{
    return ((flags >> bit) & 1) ? true : false;
}

extern CRules *g_rules;

// MovementAnimController tuning constants in .rdata (0x00B59A60..0x00B59A80).
extern const float kMoveAnimMinMotionWeight = 0.01f;   // 0x00B59A60 (StartLeafClips)
extern const float kMoveAnimMaxBlend = 0.5f;           // 0x00B59A64
extern const float kMoveAnimSpeedEpsilon = 1e-5f;      // 0x00B59A68
static const float s_straightStartMaxDegrees = 45.0f;  // 0x00B59A6C
static const float s_halfTurnStartMinDegrees = 157.5f; // 0x00B59A70
static const float kMoveAnimTurnMinDegrees = 30.0f;    // 0x00B59A74
static const float s_turnRateExplore = 120.0f;         // 0x00B59A78
static const float s_turnRateCombat = 240.0f;          // 0x00B59A7C
static const float kMoveAnimMinPlayRate = 0.25f;       // 0x00B59A80

// The blend parameters and blend-node names (dynamic initialisers 0x00AD4DE0..0x00AD4FA0).
ECBase::ECString MovementAnimController::s_paramMotion(L"Motion");

ECBase::ECString MovementAnimController::s_paramTransition(L"Transition");

ECBase::ECString MovementAnimController::s_paramRun(L"Run");

ECBase::ECString MovementAnimController::s_paramWalk(L"Walk");

ECBase::ECString MovementAnimController::s_paramWalkBackward(L"WalkBackward");

ECBase::ECString MovementAnimController::s_paramWalkForward(L"WalkForward");

ECBase::ECString MovementAnimController::s_nameWalkForward(L"walkf");

ECBase::ECString MovementAnimController::s_nameWalkForwardLeft(L"walkfl");

ECBase::ECString MovementAnimController::s_nameWalkForwardRight(L"walkfr");

ECBase::ECString MovementAnimController::s_nameWalkBackward(L"walkb");

ECBase::ECString MovementAnimController::s_nameWalkBackwardLeft(L"walkbl");

ECBase::ECString MovementAnimController::s_nameWalkBackwardRight(L"walkbr");

ECBase::ECString MovementAnimController::s_nameRunForward(L"runf");

ECBase::ECString MovementAnimController::s_nameRunLeanLeft(L"runleanl");

ECBase::ECString MovementAnimController::s_nameRunLeanRight(L"runleanr");

// The leaf blend nodes of each tree (dynamic initializers 0x00AD4FC0 159B, 0x00AD5060 199B, verified exact match).
static ECBase::ECString s_leafNamesNonCombatList[5] = {
    MovementAnimController::s_nameWalkForward, MovementAnimController::s_nameWalkBackward,
    MovementAnimController::s_nameRunForward, MovementAnimController::s_nameRunLeanLeft,
    MovementAnimController::s_nameRunLeanRight};

static ECBase::ECString s_leafNamesCombatList[7] = {
    MovementAnimController::s_nameWalkForward,      MovementAnimController::s_nameWalkForwardLeft,
    MovementAnimController::s_nameWalkForwardRight, MovementAnimController::s_nameWalkBackward,
    MovementAnimController::s_nameWalkBackwardLeft, MovementAnimController::s_nameWalkBackwardRight,
    MovementAnimController::s_nameRunForward};

// From
// src/Animation/0x00A69A00_MovementAnimController_MovementAnimController.cpp
// FUNCTION: 0x00A69A00
MovementAnimController::~MovementAnimController()
{
    if (data.lean)
    {
        delete data.lean;
        data.lean = 0;
    }
    if (data.incline)
    {
        delete data.incline;
        data.incline = 0;
    }
}

// From src/Animation/0x00A69AA0_MovementAnimController_StopLeafClips.cpp
// FUNCTION: 0x00A69AA0
void MovementAnimController::StopLeafClips()
{
    if (data.leafClipsRunning)
    {
        data.leafClipsRunning = false;
        ECBase::ECDynArray<ECBase::ECString> *names = data.combat ? &s_leafNamesCombat : &s_leafNamesNonCombat;
        data.animBase->StopClipGroup(names);
        data.appliedPlayRate = 0.0f;
    }
}

// From src/Animation/0x00A69AD0_MovementAnimController_StartLeafClips.cpp
// FUNCTION: 0x00A69AD0
void MovementAnimController::StartLeafClips(unsigned int offset)
{
    if (data.leafClipsRunning && !(data.animBase->GetWeight(&s_paramMotion, 0) < 0.01f))
    {
        return;
    }
    data.leafClipsRunning = true;
    ECBase::ECDynArray<ECBase::ECString> *names = data.combat ? &s_leafNamesCombat : &s_leafNamesNonCombat;
    data.animBase->ForwardClipGroup40(names, 1.0f, (float)offset + data.leafStartOffset);
    data.leafStartOffset = 0.0f;
    data.appliedPlayRate = 1.0f;
}

// From src/Animation/0x00A69B50_MovementAnimController_ComputeRunBlend.cpp
// FUNCTION: 0x00A69B50
float MovementAnimController::ComputeRunBlend(float speed)
{
    float result = 0.0f;
    unsigned char f = (unsigned char)(data.moveFlags >> 1);
    if (!(f & 1))
    {
        if (data.combat)
        {
            result = 1.0f;
        }
        else if (speed > data.speeds.gameSpeeds[0])
        {
            result = speed / data.speeds.gameSpeeds[1];
        }
    }
    return result;
}

// From src/Animation/0x00A69BA0_MovementAnimController_GetTransitionClipId.cpp
// FUNCTION: 0x00A69BA0
int MovementAnimController::GetTransitionClipId(char forceNextStop)
{
    int clipId = 0;
    if (s_startStopEnabled != 0 && !data.strafing)
    {
        if (forceNextStop != 0 || data.mode != 8 || (clipId = data.transitionClip) == 0)
        {
            clipId = data.nextStopClip;
        }
        if (clipId == 1)
        {
            clipId = 0;
        }
    }
    return clipId;
}

// From src/Animation/0x00A69BD0_MovementAnimController_SetRunLeanWeights.cpp
// FUNCTION: 0x00A69BD0
void MovementAnimController::SetRunLeanWeights(float leanValue, float blend)
{
    float rightWeight = 0.0f;
    float leftWeight = 0.0f;
    if (data.moveFlags & 0xc)
    {
        if (leanValue > 0.0f)
        {
            rightWeight = leanValue;
        }
        else if (leanValue < 0.0f)
        {
            leftWeight = -leanValue;
        }
    }
    else
    {
        data.lean->Reset();
    }
    data.animBase->SetWeight(&s_nameRunLeanRight, rightWeight, blend, 0);
    data.animBase->SetWeight(&s_nameRunLeanLeft, leftWeight, blend, 0);
}

// From src/Animation/0x00A69C70_MovementAnimController_IsRunSpeed.cpp
// FUNCTION: 0x00A69C70
bool MovementAnimController::IsRunSpeed(float speed) const
{
    bool r = false;
    if (speed > data.speeds.gameSpeeds[1] - static_cast<double>(Math::EPSILON))
        r = true;
    return r;
}

// From src/Animation/0x00A69C90_MovementAnimController_SetState.cpp
// FUNCTION: 0x00A69C90
void MovementAnimController::SetState(int state)
{
    data.previousInput.state = this->data.input.state;
    this->data.input.state = state;
    if (state != 0)
    {
        data.active = true;
    }
}

// From src/Animation/0x00A69CC0_MovementAnimController_ActivateTree.cpp
// FUNCTION: 0x00A69CC0
void MovementAnimController::ActivateTree()
{
    data.animBase->SetWeight(currentTreeName, 1.0f, data.blend, 0);
}

// From src/Animation/0x00A69CF0_MovementAnimController_ZeroTreeWeights.cpp
// FUNCTION: 0x00A69CF0
void MovementAnimController::ZeroTreeWeights()
{
    data.animBase->SetWeight(currentTreeName, 0.0f, data.blend, 0);
    data.animBase->SetWeight(&s_paramTransition, 0.0f, data.blend, 0);
    data.animBase->SetWeight(&s_paramMotion, 0.0f, data.blend, 0);
    data.animBase->SetWeight(&s_paramWalk, 0.0f, data.blend, 0);
    data.animBase->SetWeight(&s_paramWalkBackward, 0.0f, data.blend, 0);
    data.animBase->SetWeight(&s_paramWalkForward, 0.0f, data.blend, 0);
    data.animBase->SetWeight(&s_paramRun, 0.0f, data.blend, 0);
}

// From src/Animation/0x00A69DF0_MovementAnimController_DeactivateWhenFaded.cpp
// FUNCTION: 0x00A69DF0
void MovementAnimController::DeactivateWhenFaded()
{
    float w = data.animBase->GetWeight(currentTreeName, 0);
    if (w < Math::EPSILON)
    {
        ZeroTreeWeights();
        StopLeafClips();
        data.active = false;
    }
}

// From src/Animation/0x00A69E30_MovementAnimController_ApplyModeWeights.cpp
// FUNCTION: 0x00A69E30
void MovementAnimController::ApplyModeWeights()
{
    switch (data.mode)
    {
    case 4:
    case 8:
    case 0x10:
        data.animBase->SetWeight(&s_paramTransition, 1.0f, data.blend, 0);
        break;
    case 2:
        data.animBase->SetWeight(&s_paramMotion, 1.0f, data.blend, 0);
        break;
    }
    if (data.mode != 1)
    {
        StartLeafClips(0);
    }
}

// From
// src/Animation/0x00A69EC0_MovementAnimController_MovementAnimController.cpp
// FUNCTION: 0x00A69EC0
MovementAnimController::MovementAnimController(AnimBase *animBase) : data(animBase)
{
    currentTreeName = &movementTreeName;
    ZeroTreeWeights();
}

// FUNCTION: 0x00A6A090 MovementAnimController::`scalar deleting destructor'

static inline float DotXYZ(const Math::Vector4f &lhs, const Math::Vector4f &rhs)
{
    return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
}

// From src/Animation/0x00A6A0B0_MovementAnimController_ComputeMoveFlags.cpp
// FUNCTION: 0x00A6A0B0
unsigned int MovementAnimController::ComputeMoveFlags(int dt)
{
    static const float s_forwardSectorMaxDegrees = 89.0f;
    static const float s_backwardSectorMinDegrees = 91.0f;
    static const float s_directBackwardMinDegrees = 179.0f;
    unsigned int flags = 0;
    float dot = DotXYZ(data.input.facing, data.input.desiredFacing);
    const Math::Vector4f &heading = data.input.facing;
    if (dot < 1.0f)
    {
        flags = 4;
        float cross = data.input.desiredFacing.y * heading.x - heading.y * data.input.desiredFacing.x;
        if (!(cross > 0.0f))
        {
            flags = 8;
        }
    }
    data.straightShare = 1.0f;
    if (data.input.speed > 0.0f)
    {
        if (data.strafing)
        {
            const Math::Vector4f &motion = data.input.movementDirection;
            float ang = Vector3::AngleBetween(&motion, &heading);

            if (ang < s_forwardSectorMaxDegrees)
            {
                flags |= 1;
                if (ang < 1.0f)
                    data.straightShare = 1.0f;
                else
                    data.straightShare = (float)((90.0 - ang) / 90.0);
            }
            else if (ang > s_backwardSectorMinDegrees)
            {
                flags |= 2;
                if (ang > s_directBackwardMinDegrees)
                    data.straightShare = 1.0f;
                else
                    data.straightShare = (float)((ang - 90.0) / 90.0);
            }
            else
                data.straightShare = 0.0f;

            if (ang < s_directBackwardMinDegrees && ang > 1.0f)
            {
                Math::Vector4f cross;
                Math::Vector4f *turn = Vector3::Cross(&cross, &motion, &heading);
                if (turn->z < 0.0f)
                    flags |= 0x10;
                else
                    flags |= 0x20;
            }
        }
        else
        {
            const Math::Vector4f &direction = data.input.desiredFacing;
            float dot2 = DotXYZ(direction, data.input.movementDirection);
            if (dot2 > 0.0f)
            {
                flags |= 1;
            }
            else
            {
                flags |= 2;
            }
            float d = data.previousInput.position.z - data.input.position.z;
            if (fabsf(d) > Math::EPSILON)
            {
                flags |= 0x40;
            }
        }
    }
    return flags;
}

// From src/Animation/0x00A6A2B0_MovementAnimController_ClearTransition.cpp
// FUNCTION: 0x00A6A2B0
void MovementAnimController::ClearTransition()
{
    if (data.transitionClip != 0)
    {
        AnimClip *t = data.animBase->rootMotion.clip;
        if (t != 0 && t->id == data.transitionClip)
        {
            data.animBase->rootMotion.Reset();
        }
        data.animBase->SetWeightById(data.transitionClip, 0.0f, data.blend, 0);
        data.transitionClip = 0;
    }
}

// From src/Animation/0x00A6A300_MovementAnimController_PlayTransition.cpp
// FUNCTION: 0x00A6A300
void MovementAnimController::PlayTransition(unsigned int clipId, float speed)
{
    int previousTransition = data.transitionClip;
    ClearTransition();
    ECBase::ECString *clipTree = data.animBase->GetClipRootTreeName(clipId);
    ECBase::ECString *transitionTree = data.animBase->FindTreeNameForClip(&s_paramTransition);
    bool playing = false;
    if (transitionTree == clipTree)
    {
        playing = data.animBase->PlayAnimationById(clipId, speed, 0.0f, 1.0f, data.blend, 0, true);
    }
    if (!playing)
    {
        EndTransition();
    }
    else
    {
        double weight;
        float *curve;
        AnimBase *animBase = data.animBase;
        data.transitionClip = clipId;
        unsigned int nextAnimId = animBase->nextAnimId;
        weight = animBase->GetWeightById(nextAnimId, 0);
        if (weight > 0.999999f)
        {
            SetBlankAnimation(this, 0, 2.5f, L"", L"");
            curve = data.animBase->FindBlendCurve(nextAnimId, clipId, 0, 0);
            if (curve != 0)
            {
                data.animBase->SetBlendCurveById(nextAnimId, curve, 0, 0);
                data.animBase->SetRootBlendCurveById(nextAnimId, curve, false);
                data.animBase->SetBlendCurveById(clipId, curve, 1, 0);
                ActivateTree();
                data.animBase->SetWeight(&s_paramMotion, 0.0f, data.blend, 0);
                data.animBase->SetWeight(&s_paramTransition, 1.0f, data.blend, 0);
                return;
            }
        }
        else
        {
            weight = data.animBase->GetWeight(&s_paramMotion, 0);
            if (weight > 0.999999f)
            {
                weight = data.animBase->GetWeight(&s_paramRun, 0);
                animBase = data.animBase;
                if (weight > 0.999999f)
                {
                    curve = animBase->FindBlendCurve(0x46, clipId, 0, 0);
                }
                else
                {
                    weight = animBase->GetWeight(&s_paramWalk, 0);
                    if (!(weight > 0.999999f))
                        goto defaultBlend;
                    double forwardWeight = data.animBase->GetWeight(&s_paramWalkForward, 0);
                    double backwardWeight = data.animBase->GetWeight(&s_paramWalkBackward, 0);
                    animBase = data.animBase;
                    if (forwardWeight > backwardWeight)
                    {
                        curve = animBase->FindBlendCurve(0x38, clipId, 0, 0);
                    }
                    else
                    {
                        curve = animBase->FindBlendCurve(0x37, clipId, 0, 0);
                    }
                }
                if (curve != 0)
                {
                    data.animBase->SetBlendCurveById(clipId, curve, 1, 0);
                    data.animBase->SetBlendCurve(&s_paramTransition, curve, true, 0);
                    data.animBase->SetBlendCurve(&s_paramMotion, curve, false, 0);
                    ActivateTree();
                    data.animBase->SetWeightById(nextAnimId, 0.0f, data.blend, 0);
                    data.animBase->SetRootWeightById(nextAnimId, 0.0f, data.blend);
                    SetBlankAnimation(this, 0, 2.5f, L"", L"");
                    return;
                }
            }
            else
            {
                if (previousTransition != 0)
                {
                    curve = data.animBase->FindBlendCurve(previousTransition, clipId, 0, 0);
                    if (curve != 0)
                    {
                        data.animBase->SetBlendCurveById(clipId, curve, 1, 0);
                        data.animBase->SetBlendCurveById(previousTransition, curve, 0, 0);
                        return;
                    }
                }
            }
        }
    defaultBlend:
        data.animBase->SetWeightById(nextAnimId, 0.0f, data.blend, 0);
        data.animBase->SetRootWeightById(nextAnimId, 0.0f, data.blend);
        SetBlankAnimation(this, 0, 2.5f, L"", L"");
        ActivateTree();
        data.animBase->SetWeight(&s_paramMotion, 0.0f, data.blend, 0);
        data.animBase->SetWeight(&s_paramTransition, 1.0f, data.blend, 0);
    }
}

// From src/Animation/0x00A6A7E0_MovementAnimController_ComputeMotionClass.cpp
// FUNCTION: 0x00A6A7E0
void MovementAnimController::ComputeMotionClass()
{
    unsigned char f = (unsigned char)(data.moveFlags >> 1);
    if (f & 1)
    {
        data.motionClass = 3;
        return;
    }
    if (TestFlag(data.moveFlags, 0))
    {
        float blend = ComputeRunBlend(data.input.speed);
        if (blend > 0.5f)
        {
            data.motionClass = 1;
        }
        else
        {
            data.motionClass = 2;
        }
        return;
    }
    data.motionClass = 0;
}

// From src/Animation/0x00A6A830_MovementAnimController_OnEnterMotionMode.cpp
// FUNCTION: 0x00A6A830
void MovementAnimController::OnEnterMotionMode(int oldMode, unsigned int offset)
{
    StartLeafClips(offset);
    switch (oldMode)
    {
    case 1:
    case 4:
    case 8:
        data.blend = 4.0f;
        break;
    }
    ClearTransition();
    unsigned int animId = data.animBase->nextAnimId;
    data.animBase->SetWeightById(animId, 0.0f, data.blend, 0);
    data.animBase->SetRootWeightById(animId, 0.0f, data.blend);
    SetBlankAnimation(this, 0, 2.5f, L"", L"");
    ActivateTree();
    data.animBase->SetWeight(&s_paramMotion, 1.0f, data.blend, 0);
    data.animBase->SetWeight(&s_paramTransition, 0.0f, data.blend, 0);
}

// From src/Animation/0x00A6A9A0_MovementAnimController_ComputeRunLean.cpp
// FUNCTION: 0x00A6A9A0
float MovementAnimController::ComputeRunLean(int dtMs, const Math::Vector4f *heading, float speed)
{
    float result = 0.0f;
    if (data.lean != 0 && !data.combat && data.animBase->HasAnimationById(0x42, *currentTreeName))
    {
        ECBase::ECString *tree = currentTreeName;
        AnimBase *animation = data.animBase;
        if (animation->HasAnimationById(0x41, *tree) && IsRunSpeed(speed))
        {
            unsigned int flags = data.moveFlags;
            bool bit4 = ((flags >> 4) & 1) != 0;
            bool bit5 = ((flags >> 5) & 1) != 0;
            if (!bit4 && !bit5)
            {
                result = data.lean->Update(dtMs, heading);
                if (result == 0.0f && data.lean->lean != 0.0f)
                {
                    result = data.lean->Decay(dtMs);
                }
            }
        }
    }
    return result;
}

// From src/Animation/0x00A6AA70_MovementAnimController_ComputePlayRate.cpp
// FUNCTION: 0x00A6AA70
float MovementAnimController::ComputePlayRate(float speed)
{
    float highAnimSpeed;
    float highGameSpeed;
    float lowAnimSpeed;
    float lowGameSpeed;
    float ratio;
    if (data.combat)
    {
        if (data.strafing)
        {
            highAnimSpeed = data.speeds.animSpeeds[2];
        }
        else
        {
            highAnimSpeed = data.speeds.animSpeeds[3];
        }
        lowAnimSpeed = highAnimSpeed;
        highGameSpeed = data.speeds.gameSpeeds[2];
        lowGameSpeed = highGameSpeed;
    }
    else
    {
        lowAnimSpeed = data.speeds.animSpeeds[0];
        highAnimSpeed = data.speeds.animSpeeds[1];
        lowGameSpeed = data.speeds.gameSpeeds[0];
        highGameSpeed = data.speeds.gameSpeeds[1];
    }
    float highSpeedRatio = speed / highAnimSpeed;
    ratio = highSpeedRatio;
    if (fabs(highGameSpeed - lowGameSpeed) > Math::EPSILON)
    {
        if (highGameSpeed - Math::EPSILON < speed)
        {
            ratio = highSpeedRatio;
        }
        else if (speed < lowGameSpeed - Math::EPSILON)
        {
            ratio = speed / lowAnimSpeed;
        }
        else
        {
            float lowRate = lowGameSpeed / lowAnimSpeed;
            float highRate = highGameSpeed / highAnimSpeed;
            float fraction = (speed - lowGameSpeed) / (highGameSpeed - lowGameSpeed);
            ratio = lowRate + fraction * (highRate - lowRate);
        }
    }
    float result = data.playRateMultiplier * ratio;
    return result;
}

// From src/Animation/0x00A6ABF0_MovementAnimController_EnterIdle.cpp
// FUNCTION: 0x00A6ABF0
void MovementAnimController::EnterIdle()
{
    if (data.lean)
    {
        data.lean->Reset();
    }
    if (data.animBase->currentAnimId == 0)
    {
        SetBlankAnimation(this, 1, L"", L"");
        data.animBase->nextAnimId = 1;
    }
    data.animBase->SetWeight(currentTreeName, 0.0f, data.blend, 0);
    DeactivateWhenFaded();
}

// From src/Animation/0x00A6ACF0_MovementAnimController_StopTriggerGuard.cpp
// FUNCTION: 0x00A6ACF0
float MovementAnimController::StopTriggerGuard()
{
    float r = 0.0f;
    AnimClip *node = data.animBase->GetNodeById(GetTransitionClipId(0));
    if (node != 0)
    {
        float sum = node->endTranslation.y * node->endTranslation.y + node->endTranslation.x * node->endTranslation.x +
                    node->endTranslation.z * node->endTranslation.z;
        r = (float)((double)sqrtf(sum) * 0.25);
    }
    return r;
}

// From src/Animation/0x00A6AD50_MovementAnimController_EnterStop.cpp
// FUNCTION: 0x00A6AD50
void MovementAnimController::EnterStop()
{
    if (data.lean)
    {
        data.lean->Reset();
    }
    int clip = GetTransitionClipId(1);
    if (clip != 0)
    {
        float rate = 1.0f;
        if (data.input.remainingDistance >= 0.0f)
        {
            AnimClip *node = data.animBase->GetNodeById(clip);
            if (node)
            {
                Math::Vector4f gob(0.0f, 0.0f, 0.0f);
                node->GetGobTranslation(0, &gob);
                float mag = Vector3::Magnitude(node->endTranslation);
                double r = data.input.remainingDistance / mag;
                if (r < kMoveAnimMinPlayRate)
                {
                    r = kMoveAnimMinPlayRate;
                }
                rate = (float)r;
            }
        }
        PlayTransition(clip, 1.0f);
        data.animBase->rootMotion.translationScale = rate;
        data.nextStopClip = 0;
        return;
    }
    EndTransition();
    data.nextStopClip = 0;
}

// From src/Animation/0x00A6AE30_MovementAnimController_EnterStart.cpp
// FUNCTION: 0x00A6AE30
void MovementAnimController::EnterStart()
{
    float yawScale = 1.0f;
    float translationScale = 1.0f;
    unsigned int clip;
    if (s_startStopEnabled && !data.strafing)
    {
        if (IsBackward())
        {
            clip = 0x56;
        }
        else
        {
            if (!TestFlag(data.moveFlags, 0))
                goto end;
            float angle = Vector3::AngleBetween(&data.input.movementDirection, &data.input.facing);
            bool odd = (data.moveFlags >> 2) & 1;
            bool running = IsRunSpeed(data.input.targetSpeed);
            if (angle < s_straightStartMaxDegrees)
                clip = running ? 0x54 : 0x55;
            else if (angle < s_halfTurnStartMinDegrees)
            {
                yawScale = angle / 90.0;
                if (odd)
                    clip = running ? 0x5c : 0x5e;
                else
                    clip = running ? 0x5b : 0x5d;
            }
            else
            {
                yawScale = angle / 180.0;
                if (odd)
                    clip = running ? 0x58 : 0x5a;
                else
                    clip = running ? 0x57 : 0x59;
            }
        }
        AnimClip *node = data.animBase->GetNodeById(clip);
        if (node)
        {
            float length = sqrtf(
                (node->endTranslation.y * node->endTranslation.y + node->endTranslation.x * node->endTranslation.x) +
                node->endTranslation.z * node->endTranslation.z);
            if (data.input.remainingDistance > 0.0f && data.input.remainingDistance < length)
                translationScale = data.input.remainingDistance / length;
        }
        PlayTransition(clip, 1.0f);
        data.animBase->rootMotion.SetYawScale(yawScale);
        data.animBase->rootMotion.translationScale = translationScale;
        return;
    }
end:
    EndTransition();
}

// From src/Animation/0x00A6AFF0_MovementAnimController_EnterTurnInPlace.cpp
// FUNCTION: 0x00A6AFF0
void MovementAnimController::EnterTurnInPlace()
{
    float angle = Vector3::AngleBetween(&data.input.desiredFacing, &data.input.facing);
    if (angle > kMoveAnimTurnMinDegrees)
    {
        unsigned int id;
        unsigned int flags = data.moveFlags;
        if (TestFlag(flags, 2))
        {
            id = 0x3d;
        }
        else
        {

            if (!(TestFlag(flags, 3)))
            {
                goto fail;
            }
            id = 0x3b;
        }
        AnimClip *clip = data.animBase->GetNodeById(id);
        if (clip)
        {
            int len = clip->GetLengthMs();
            float maxRate = data.combat ? 3.0f : 1.3f;
            float turnRate = data.combat ? s_turnRateCombat : s_turnRateExplore;
            float rate = ((float)len * 0.001f * (turnRate / angle)) > maxRate
                             ? maxRate
                             : ((float)len * 0.001f * (turnRate / angle));
            PlayTransition(id, rate);
            Quaternion q;
            q.x = 0.0f;
            q.y = 0.0f;
            q.z = 0.0f;
            q.w = 1.0f;
            clip->GetGobRotation(len, &q);
            float yaw = Quaternion::Yaw(&q);
            float scale = 0.0f;
            if (yaw > Math::EPSILON || yaw < -Math::EPSILON)
            {
                scale = fabs(angle / yaw);
            }
            data.animBase->rootMotion.SetYawScale(scale);
            return;
        }
    }
fail:
    EndTransition();
}

// The animation ids OnAnimEvent tests (0x00B59A84, 0x00B59A98).
static const MovementAnimController::MovementAnimId s_runAnimIdList[5] = {
    static_cast<MovementAnimController::MovementAnimId>(70), static_cast<MovementAnimController::MovementAnimId>(71),
    static_cast<MovementAnimController::MovementAnimId>(72), static_cast<MovementAnimController::MovementAnimId>(66),
    static_cast<MovementAnimController::MovementAnimId>(65)};

static const MovementAnimController::MovementAnimId s_walkAnimIdList[8] = {
    static_cast<MovementAnimController::MovementAnimId>(56), static_cast<MovementAnimController::MovementAnimId>(79),
    static_cast<MovementAnimController::MovementAnimId>(78), static_cast<MovementAnimController::MovementAnimId>(57),
    static_cast<MovementAnimController::MovementAnimId>(52), static_cast<MovementAnimController::MovementAnimId>(55),
    static_cast<MovementAnimController::MovementAnimId>(54), static_cast<MovementAnimController::MovementAnimId>(53)};

// From src/Animation/0x00A6B180_MovementAnimController_SetInput.cpp
// FUNCTION: 0x00A6B180
void MovementAnimController::SetInput(const MovementInput *in)
{
    _mm_store_ps(&data.previousInput.position.x, data.input.position.v);
    _mm_store_ps(&data.previousInput.movementDirection.x, data.input.movementDirection.v);
    _mm_store_ps(&data.previousInput.desiredFacing.x, data.input.desiredFacing.v);
    _mm_store_ps(&data.previousInput.facing.x, data.input.facing.v);
    _mm_store_ps(&data.previousInput.groundNormal.x, data.input.groundNormal.v);
    data.previousInput.speed = data.input.speed;
    data.previousInput.targetSpeed = data.input.targetSpeed;
    data.previousInput.remainingDistance = data.input.remainingDistance;
    data.input.position.v = in->position.v;
    data.input.movementDirection.v = in->movementDirection.v;
    data.input.desiredFacing.v = in->desiredFacing.v;
    data.input.facing.v = in->facing.v;
    data.input.groundNormal.v = in->groundNormal.v;
    data.input.speed = in->speed;
    data.input.targetSpeed = in->targetSpeed;
    data.input.remainingDistance = in->remainingDistance;
}

ECBase::ECDynArray<MovementAnimController::MovementAnimId> MovementAnimController::s_runAnimIds(s_runAnimIdList, 5);

ECBase::ECDynArray<MovementAnimController::MovementAnimId> MovementAnimController::s_walkAnimIds(s_walkAnimIdList, 8);

// FUNCTION: 0x00A6B250 std::_Copy_opt<ECBase::ECString const*,ECBase::ECString*>

// From src/Animation/0x00A6B2B0_MovementAnimController_LoadAppearance.cpp
// FUNCTION: 0x00A6B2B0
void MovementAnimController::LoadAppearance(unsigned short appearanceRow, char gender)
{
    if (data.appearanceRow != appearanceRow)
    {
        if (data.lean)
        {
            delete data.lean;
            data.lean = 0;
        }
        if (data.incline)
        {
            delete data.incline;
            data.incline = 0;
        }
        bool hasAppearance = g_rules->FindRow(2, appearanceRow) != -1;
        if (hasAppearance)
        {
            data.lean = new LeanController();
            data.incline = new InclineController();
        }
        data.appearanceRow = appearanceRow;
        bool foundTrees = g_rules->GetString(2, appearanceRow, 0xeb48d02a, &movementTreeName) &&
                          g_rules->GetString(2, data.appearanceRow, 0x75f492ec, &combatTreeName);
        if (movementTreeName.size() > 0)
        {
            movementTreeName.resize(movementTreeName.size() - 4);
        }
        if (combatTreeName.size() > 0)
        {
            combatTreeName.resize(combatTreeName.size() - 4);
        }
        if (foundTrees && gender == 2)
        {
            bool hasFemaleTree;
            hasFemaleTree = ECResMan::Manager()->HasResource(movementTreeName + L"_fem.anb");
            if (hasFemaleTree)
            {
                movementTreeName.append(L"_fem");
            }
            hasFemaleTree = ECResMan::Manager()->HasResource(combatTreeName + L"_fem.anb");
            if (hasFemaleTree)
            {
                combatTreeName.append(L"_fem");
            }
        }
        AnimBase *animBase = data.animBase;
        animBase->SetWeight(currentTreeName, 0.0f, 4.0f, 0);
        Data::Speeds defaults;
        data.speeds = defaults;
        data.combat = false;
        g_rules->GetFloat(2, data.appearanceRow, 0x7fb8c4e9, &data.speeds.animSpeeds[2]);
        g_rules->GetFloat(2, data.appearanceRow, 0x10727878, &data.speeds.animSpeeds[3]);
        g_rules->GetFloat(2, data.appearanceRow, 0xcd9cc343, &data.speeds.animSpeeds[0]);
        g_rules->GetFloat(2, data.appearanceRow, 0xbd6d4446, &data.speeds.animSpeeds[1]);
        g_rules->GetFloat(2, data.appearanceRow, 0x958f23c8, &data.speeds.gameSpeeds[0]);
        g_rules->GetFloat(2, data.appearanceRow, 0xa0dcd78c, &data.speeds.gameSpeeds[1]);
        g_rules->GetFloat(2, data.appearanceRow, 0xdc3ebb2, &data.speeds.gameSpeeds[2]);
    }
}

ECBase::ECDynArray<ECBase::ECString> MovementAnimController::s_leafNamesNonCombat(s_leafNamesNonCombatList, 5);

ECBase::ECDynArray<ECBase::ECString> MovementAnimController::s_leafNamesCombat(s_leafNamesCombatList, 7);

// From src/Animation/0x00A6B5D0_MovementAnimController_UpdatePlayRate.cpp
// FUNCTION: 0x00A6B5D0
void MovementAnimController::UpdatePlayRate()
{
    float rate = ComputePlayRate(data.input.speed);
    if (rate >= 0.0f && rate != data.appliedPlayRate)
    {
        data.appliedPlayRate = rate;
        ECBase::ECDynArray<ECBase::ECString> *arr = &s_leafNamesCombat;
        if (!data.combat)
        {
            arr = &s_leafNamesNonCombat;
        }
        unsigned count = arr->InlineSize();
        for (unsigned i = 0; i < count; ++i)
        {
            const ECBase::ECString *name = &(*arr)[i];
            data.animBase->SetSpeed(name, rate, 0);
        }
    }
}

// From src/Animation/0x00A6B6C0_MovementAnimController_OnEnterIdleMode.cpp
// FUNCTION: 0x00A6B6C0
void MovementAnimController::OnEnterIdleMode(int oldMode)
{
    switch (oldMode)
    {
    case 2:
    case 4:
    case 8:
    case 0x10:
        data.blend = 4.0f;
        EnterIdle();
    }
    ClearTransition();
}

// From src/Animation/0x00A6B710_MovementAnimController_OnEnterStartMode.cpp
// FUNCTION: 0x00A6B710
void MovementAnimController::OnEnterStartMode(int oldMode)
{
    data.leafStartOffset = 0.0f;
    data.nextStopClip = 0;
    switch (oldMode)
    {
    case 1:
    case 4:
    case 8:
    case 0x10:
        data.blend = 4.0f;
        EnterStart();
        break;
    }
}

// From src/Animation/0x00A6B760_MovementAnimController_OnEnterStopMode.cpp
// FUNCTION: 0x00A6B760
void MovementAnimController::OnEnterStopMode(int oldMode)
{
    switch (oldMode)
    {
    case 2:
    case 4:
        data.blend = 4.0f;
        EnterStop();
        break;
    }
}

// From src/Animation/0x00A6B780_MovementAnimController_OnEnterTurnMode.cpp
// FUNCTION: 0x00A6B780
void MovementAnimController::OnEnterTurnMode(int oldMode)
{
    switch (oldMode)
    {
    case 1:
    case 0x10:
        data.blend = 4.0f;
        EnterTurnInPlace();
        break;
    }
}

// From src/Animation/0x00A6B7A0_MovementAnimController_UpdateMotionWeights.cpp
// FUNCTION: 0x00A6B7A0
void MovementAnimController::UpdateMotionWeights(int dt)
{
    if (data.animBase != 0)
    {
        UpdatePlayRate();
        unsigned int flags = data.moveFlags;
        unsigned char shifted = (unsigned char)(flags >> 1);
        if ((shifted & 1) != 0)
        {
            data.animBase->SetWeight(&s_nameWalkBackward, 1.0f, data.blend, 0);
        }
        else if ((flags & 1) != 0)
        {
            if (!data.combat)
            {
                float lean = 0.0f;
                if ((flags & 0xc) != 0)
                {
                    lean = ComputeRunLean(dt, &data.input.facing, data.input.speed);
                }
                float w = 1.0f - fabsf(lean);
                data.animBase->SetWeight(&s_nameWalkForward, w, data.blend, 0);
                data.animBase->SetWeight(&s_nameRunForward, w, data.blend, 0);
                SetRunLeanWeights(lean, data.blend);
            }
            else
            {
                data.animBase->SetWeight(&s_nameRunForward, 1.0f, data.blend, 0);
            }
        }
        float rb = ComputeRunBlend(data.input.speed);
        data.animBase->SetWeight(&s_paramWalk, 1.0f - rb, data.blend, 0);
        data.animBase->SetWeight(&s_paramRun, rb, data.blend, 0);
        unsigned char s2 = (unsigned char)(data.moveFlags >> 1);
        if ((s2 & 1) != 0)
        {
            data.animBase->SetWeight(&s_paramWalkBackward, 1.0f, data.blend, 0);
            data.animBase->SetWeight(&s_paramWalkForward, 0.0f, data.blend, 0);
        }
        else
        {
            data.animBase->SetWeight(&s_paramWalkForward, 1.0f, data.blend, 0);
            data.animBase->SetWeight(&s_paramWalkBackward, 0.0f, data.blend, 0);
        }
        data.blend = 4.0f;
    }
}

// From src/Animation/0x00A6B9B0_MovementAnimController_UpdateStrafeWeights.cpp
// FUNCTION: 0x00A6B9B0
void MovementAnimController::UpdateStrafeWeights(int dt)
{
    if (data.animBase == 0)
    {
        return;
    }
    UpdatePlayRate();
    float side = 1.0f - data.straightShare;
    if (IsBackward())
    {
        data.animBase->SetWeight(&s_nameWalkBackward, data.straightShare, data.blend, 0);
        if (IsLeft())
        {
            data.animBase->SetWeight(&s_nameWalkBackwardLeft, side, data.blend, 0);
            data.animBase->SetWeight(&s_nameWalkBackwardRight, 0.0f, data.blend, 0);
        }
        else if (IsRight())
        {
            data.animBase->SetWeight(&s_nameWalkBackwardLeft, 0.0f, data.blend, 0);
            data.animBase->SetWeight(&s_nameWalkBackwardRight, side, data.blend, 0);
        }
        else
        {
            data.animBase->SetWeight(&s_nameWalkBackwardLeft, 0.0f, data.blend, 0);
            data.animBase->SetWeight(&s_nameWalkBackwardRight, 0.0f, data.blend, 0);
        }
    }
    else
    {
        data.animBase->SetWeight(&s_nameWalkForward, data.straightShare, data.blend, 0);
        if (IsLeft())
        {
            data.animBase->SetWeight(&s_nameWalkForwardLeft, side, data.blend, 0);
            data.animBase->SetWeight(&s_nameWalkForwardRight, 0.0f, data.blend, 0);
        }
        else if (IsRight())
        {
            data.animBase->SetWeight(&s_nameWalkForwardLeft, 0.0f, data.blend, 0);
            data.animBase->SetWeight(&s_nameWalkForwardRight, side, data.blend, 0);
        }
        else
        {
            data.animBase->SetWeight(&s_nameWalkForwardLeft, 0.0f, data.blend, 0);
            data.animBase->SetWeight(&s_nameWalkForwardRight, 0.0f, data.blend, 0);
        }
    }
    data.animBase->SetWeight(&s_paramWalk, 1.0f, data.blend, 0);
    data.animBase->SetWeight(&s_paramRun, 0.0f, data.blend, 0);
    if (IsBackward())
    {
        data.animBase->SetWeight(&s_paramWalkBackward, 1.0f, data.blend, 0);
        data.animBase->SetWeight(&s_paramWalkForward, 0.0f, data.blend, 0);
    }
    else
    {
        data.animBase->SetWeight(&s_paramWalkForward, 1.0f, data.blend, 0);
        data.animBase->SetWeight(&s_paramWalkBackward, 0.0f, data.blend, 0);
    }
    data.blend = 4.0f;
}

// FUNCTION: 0x00A6BBE0 stdext::unchecked_copy<ECBase::ECString const*,ECBase::ECString*>

// FUNCTION: 0x00A6BC10 stdext::unchecked_copy<enum MovementAnimController::MovementAnimId const*,enum MovementAnimController::MovementAnimId*>

// From src/Animation/0x00A6BC40_MovementAnimController_SetMode.cpp
// FUNCTION: 0x00A6BC40
void MovementAnimController::SetMode(int mode, unsigned int offset)
{
    int oldMode = this->data.mode;
    this->data.mode = mode;
    switch (mode)
    {
    case 1:
        OnEnterIdleMode(oldMode);
        return;
    case 2:
        OnEnterMotionMode(oldMode, offset);
        return;
    case 4:
        OnEnterStartMode(oldMode);
        return;
    case 8:
        OnEnterStopMode(oldMode);
        return;
    case 0x10:
        OnEnterTurnMode(oldMode);
        return;
    }
}

// From src/Animation/0x00A6BCC0_MovementAnimController_UpdateNoMotion.cpp
// FUNCTION: 0x00A6BCC0
void MovementAnimController::UpdateNoMotion()
{
    if (data.mode == 2)
    {
        if (data.input.state == 3)
        {
            SetMode(8, 0);
        }
        else
        {
            SetMode(1, 0);
        }
        return;
    }
    else
    {
        if (data.mode == 4)
        {
            if (data.locked)
            {
                return;
            }
            SetMode(8, 0);
            return;
        }
        if (data.mode == 1)
        {
            if (!data.combat && (data.moveFlags & 0xc) != 0 && data.input.state == 4)
            {
                SetMode(0x10, 0);
                return;
            }
            DeactivateWhenFaded();
            return;
        }
        if (data.mode == 8)
        {
            float w = data.animBase->GetWeight(&s_paramMotion, 0);
            if (w < Math::EPSILON)
            {
                StopLeafClips();
            }
            if (data.input.state != 0)
            {
                return;
            }
            SetMode(1, 0);
            return;
        }
        if (data.mode != 0x10)
        {
            return;
        }
        if (data.input.state != 0)
        {
            return;
        }
    }
    SetMode(1, 0);
}

// From src/Animation/0x00A6BD80_MovementAnimController_UpdateMotion.cpp
// FUNCTION: 0x00A6BD80
void MovementAnimController::UpdateMotion(int dt)
{
    ComputeMotionClass();
    unsigned char a = (unsigned char)(data.previousMoveFlags >> 1);
    unsigned char b = (unsigned char)(data.moveFlags >> 1);
    if (((a ^ b) & 1) != 0)
    {
        data.nextStopClip = 0;
    }
    int m = data.mode;
    if (m == 1 || m == 0x10 || m == 8)
    {
        SetMode(4, 0);
        return;
    }
    if (m == 4)
    {
        int t = data.animBase->GetAnimationTimeById(data.transitionClip);
        if (t < 0xfa)
        {
            if (!IsRunSpeed(data.previousInput.targetSpeed) && IsRunSpeed(data.input.targetSpeed))
            {
                SetMode(4, 0);
            }
        }
    }
}

// From src/Animation/0x00A6BE10_MovementAnimController_HardStop.cpp
// FUNCTION: 0x00A6BE10
void MovementAnimController::HardStop()
{
    if (data.mode != 1)
    {
        SetMode(1, 0);
    }
    ZeroTreeWeights();
    StopLeafClips();
}

// From src/Animation/0x00A6BE40_MovementAnimController_SetCombat.cpp
// FUNCTION: 0x00A6BE40
void MovementAnimController::SetCombat(bool combat)
{
    ECBase::ECString *activeTree;
    if (this->data.combat == combat)
    {
        return;
    }
    if (movementTreeName.size() == 0)
    {
        return;
    }
    if (combatTreeName.size() == 0)
    {
        return;
    }
    bool reactivate = false;
    if (data.mode != 1)
    {
        ZeroTreeWeights();
        reactivate = true;
    }
    StopLeafClips();
    if (!combat)
    {
        activeTree = &movementTreeName;
        data.animBase->SwapTreesIfOutOfOrder(activeTree, &combatTreeName);
    }
    else
    {
        activeTree = &combatTreeName;
        data.animBase->SwapTreesIfOutOfOrder(activeTree, &movementTreeName);
    }
    currentTreeName = activeTree;
    this->data.combat = combat;
    if (combat)
    {
        switch (data.mode)
        {
        case 4:
            SetMode(2, 0);
            break;
        case 8:
        case 0x10:
            SetMode(1, 0);
            break;
        }
    }
    if (reactivate)
    {
        ActivateTree();
        ApplyModeWeights();
    }
}

// From src/Animation/0x00A6BF00_MovementAnimController_Update.cpp
// FUNCTION: 0x00A6BF00
void MovementAnimController::Update(int dt)
{
    if (data.input.state == 0 || data.input.state == 3)
    {
        data.moveFlags = 0;
    }
    else
    {
        data.moveFlags = ComputeMoveFlags(dt);
    }
    if ((data.moveFlags & 0x33) == 0)
    {
        UpdateNoMotion();
    }
    else
    {
        UpdateMotion(dt);
        if (data.mode == 2)
        {
            if (data.strafing)
            {
                UpdateStrafeWeights(dt);
            }
            else
            {
                UpdateMotionWeights(dt);
            }
        }
    }
    data.previousMoveFlags = data.moveFlags;
    data.previousInput.state = data.input.state;
}

// From src/Animation/0x00A6BF70_MovementAnimController_EndTransition.cpp
// FUNCTION: 0x00A6BF70
void MovementAnimController::EndTransition()
{
    switch (data.mode)
    {
    case 4:
        SetMode(2, 0);
        break;
    case 8:
    case 0x10:
        SetMode(1, 0);
        break;
    }
}

// From src/Animation/0x00A6BFA0_MovementAnimController_OnAnimEvent.cpp
// FUNCTION: 0x00A6BFA0
bool MovementAnimController::OnAnimEvent(AnimEvent *event)
{

    const wchar_t *text;
    bool handled = true;
    switch (event->type)
    {
    case 11:
    case 13: {
        bool found = false;
        ECBase::ECString *name = GdaTables::GetAnimName(data.transitionClip, &found);
        if (found && *name == (text = event->name))
        {
            data.locked = false;
            EndTransition();
        }
        break;
    }
    case 23: {
        bool found = false;
        ECBase::ECString *name = GdaTables::GetAnimName(data.transitionClip, &found);
        if (found && *name == (text = event->name))
            data.locked = true;
        break;
    }
    case 24: {
        bool found = false;
        ECBase::ECString *name = GdaTables::GetAnimName(data.transitionClip, &found);
        if (found && *name == (text = event->name))
            data.locked = false;
        break;
    }
    case 25: {
        double weight;
        MovementAnimId id;
        const wchar_t *eventName = event->name;
        id = static_cast<MovementAnimId>(GdaTables::GetAnimId(eventName));
        if (s_runAnimIds.VectorContains(id))
        {
            if (data.mode != 2)
                break;
            weight = data.animBase->GetWeight(&s_paramRun, 0);
            const double walkWeight = data.animBase->GetWeight(&s_paramWalk, 0);
            if (!(weight < walkWeight))
                goto nextClip;
            break;
        }
        else if (s_walkAnimIds.VectorContains(id))
        {
            if (data.mode != 2)
                break;
            weight = data.animBase->GetWeight(&s_paramWalk, 0);
            if (weight < data.animBase->GetWeight(&s_paramRun, 0))
                break;
            weight = data.animBase->GetWeight(&s_paramWalkForward, 0);
            if (!(weight < data.animBase->GetWeight(&s_paramWalkBackward, 0)))
                goto nextClip;
            break;
        }
        else if (id == 55)
        {
            if (data.mode != 2)
                break;
            weight = data.animBase->GetWeight(&s_paramWalk, 0);
            if (weight < data.animBase->GetWeight(&s_paramRun, 0))
                break;
            weight = data.animBase->GetWeight(&s_paramWalkBackward, 0);
            if (weight < data.animBase->GetWeight(&s_paramWalkForward, 0))
                break;
        }
    nextClip:
        ECBase::ECString nextName(text = event->value);
        data.nextStopClip = GdaTables::GetAnimId(nextName);
        break;
    }
    case 26: {
        ECBase::ECString value(text = event->value);
        long frame = value.WideToLongSigned();
        data.leafStartOffset = static_cast<float>(frame / 30.0);
        break;
    }
    default:
        handled = false;
        break;
    }
    return handled;
}

// FUNCTION: 0x00A6C340 std::vector<ECBase::ECString>::_Insert<ECBase::ECString const*>

// FUNCTION: 0x00A6C6C0 std::vector<enum MovementAnimController::MovementAnimId>::_Insert

// FUNCTION: 0x00A6C950 std::vector<ECBase::ECString>::_Assign<ECBase::ECString const*>

// FUNCTION: 0x00A6C9B0 std::vector<enum MovementAnimController::MovementAnimId>::_Assign

// FUNCTION: 0x00A6CA10 ECBase::ECDynArray<ECBase::ECString>::ECDynArray

// FUNCTION: 0x00A6CA90 ECBase::ECDynArray<enum MovementAnimController::MovementAnimId>::ECDynArray
template __declspec(noinline) ECBase::ECDynArray<MovementAnimController::MovementAnimId>::ECDynArray(
    const MovementAnimController::MovementAnimId *, unsigned int);

char MovementAnimController::s_startStopEnabled = 1;

// FUNCTION: 0x00AD4DE0 `dynamic initializer for 'MovementAnimController::s_paramMotion''
// FUNCTION: 0x00AD4E00 `dynamic initializer for 'MovementAnimController::s_paramTransition''
// FUNCTION: 0x00AD4E20 `dynamic initializer for 'MovementAnimController::s_paramRun''
// FUNCTION: 0x00AD4E40 `dynamic initializer for 'MovementAnimController::s_paramWalk''
// FUNCTION: 0x00AD4E60 `dynamic initializer for 'MovementAnimController::s_paramWalkBackward''
// FUNCTION: 0x00AD4E80 `dynamic initializer for 'MovementAnimController::s_paramWalkForward''
// FUNCTION: 0x00AD4EA0 `dynamic initializer for 'MovementAnimController::s_nameWalkForward''
// FUNCTION: 0x00AD4EC0 `dynamic initializer for 'MovementAnimController::s_nameWalkForwardLeft''
// FUNCTION: 0x00AD4EE0 `dynamic initializer for 'MovementAnimController::s_nameWalkForwardRight''
// FUNCTION: 0x00AD4F00 `dynamic initializer for 'MovementAnimController::s_nameWalkBackward''
// FUNCTION: 0x00AD4F20 `dynamic initializer for 'MovementAnimController::s_nameWalkBackwardLeft''
// FUNCTION: 0x00AD4F40 `dynamic initializer for 'MovementAnimController::s_nameWalkBackwardRight''
// FUNCTION: 0x00AD4F60 `dynamic initializer for 'MovementAnimController::s_nameRunForward''
// FUNCTION: 0x00AD4F80 `dynamic initializer for 'MovementAnimController::s_nameRunLeanLeft''
// FUNCTION: 0x00AD4FA0 `dynamic initializer for 'MovementAnimController::s_nameRunLeanRight''
// FUNCTION: 0x00AD4FC0 `dynamic initializer for 's_leafNamesNonCombatList''
// FUNCTION: 0x00AD5060 `dynamic initializer for 's_leafNamesCombatList''
// FUNCTION: 0x00AD5130 `dynamic initializer for 'MovementAnimController::s_runAnimIds''
// FUNCTION: 0x00AD5150 `dynamic initializer for 'MovementAnimController::s_walkAnimIds''
// FUNCTION: 0x00AD5170 `dynamic initializer for 'MovementAnimController::s_leafNamesNonCombat''
// FUNCTION: 0x00AD5190 `dynamic initializer for 'MovementAnimController::s_leafNamesCombat''
// FUNCTION: 0x00AD94F0 `dynamic atexit destructor for 'MovementAnimController::s_paramMotion''
// FUNCTION: 0x00AD9500 `dynamic atexit destructor for 'MovementAnimController::s_paramTransition''
// FUNCTION: 0x00AD9510 `dynamic atexit destructor for 'MovementAnimController::s_paramRun''
// FUNCTION: 0x00AD9520 `dynamic atexit destructor for 'MovementAnimController::s_paramWalk''
// FUNCTION: 0x00AD9530 `dynamic atexit destructor for 'MovementAnimController::s_paramWalkBackward''
// FUNCTION: 0x00AD9540 `dynamic atexit destructor for 'MovementAnimController::s_paramWalkForward''
// FUNCTION: 0x00AD9550 `dynamic atexit destructor for 'MovementAnimController::s_nameWalkForward''
// FUNCTION: 0x00AD9560 `dynamic atexit destructor for 'MovementAnimController::s_nameWalkForwardLeft''
// FUNCTION: 0x00AD9570 `dynamic atexit destructor for 'MovementAnimController::s_nameWalkForwardRight''
// FUNCTION: 0x00AD9580 `dynamic atexit destructor for 'MovementAnimController::s_nameWalkBackward''
// FUNCTION: 0x00AD9590 `dynamic atexit destructor for 'MovementAnimController::s_nameWalkBackwardLeft''
// FUNCTION: 0x00AD95A0 `dynamic atexit destructor for 'MovementAnimController::s_nameWalkBackwardRight''
// FUNCTION: 0x00AD95B0 `dynamic atexit destructor for 'MovementAnimController::s_nameRunForward''
// FUNCTION: 0x00AD95C0 `dynamic atexit destructor for 'MovementAnimController::s_nameRunLeanLeft''
// FUNCTION: 0x00AD95D0 `dynamic atexit destructor for 'MovementAnimController::s_nameRunLeanRight''
// FUNCTION: 0x00AD95E0 `dynamic atexit destructor for 's_leafNamesNonCombatList''
// FUNCTION: 0x00AD9600 `dynamic atexit destructor for 's_leafNamesCombatList''
// FUNCTION: 0x00AD9620 `dynamic atexit destructor for 'MovementAnimController::s_runAnimIds''
// FUNCTION: 0x00AD9630 `dynamic atexit destructor for 'MovementAnimController::s_walkAnimIds''
// FUNCTION: 0x00AD9640 `dynamic atexit destructor for 'MovementAnimController::s_leafNamesNonCombat''
// FUNCTION: 0x00AD9650 `dynamic atexit destructor for 'MovementAnimController::s_leafNamesCombat''
