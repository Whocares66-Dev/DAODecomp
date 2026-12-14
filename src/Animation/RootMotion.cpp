#include "PCH/AnimationPCH.h"
#include "RootMotion.h"

// Update 0x00A65ED0 loads position before targetPosition (two movaps): the
// arguments are evaluated right to left into the by-value parameters, and
// reading them through pointer locals keeps that order (read directly, or
// through an inline `*(__m128 *)&target` cast, the loads swap: score 5).
static inline __m128 SubtractPosition(__m128 target, __m128 start)
{
    const __m128 *targetValue = &target;
    const __m128 *startValue = &start;
    return _mm_sub_ps(*targetValue, *startValue);
}

// From src/Animation/0x00A65B70_RootMotion_RootMotion.cpp
// FUNCTION: 0x00A65B70
RootMotion::RootMotion()
    : position(0.0f, 0.0f, 0.0f), baseOrientation(0.0f, 0.0f, 0.0f, 1.0f), currentOrientation(0.0f, 0.0f, 0.0f, 1.0f),
      playRate(0.0f), translationScale(1.0f), yawScale(1.0f), clipTimeMs(0), clip(0), targetPosition(0.0f, 0.0f, 0.0f),
      targetYaw(0.0f), endTimeMs(0), hasTargetPosition(false), hasTargetYaw(false), runWithoutClip(false),
      pauseFactor(1.0f)
{
}

// From src/Animation/0x00A65BD0_RootMotion_Start.cpp
// FUNCTION: 0x00A65BD0
void RootMotion::Start(AnimClip *clip, const Math::Vector4f &pos, Quaternion *orientation, float rate)
{
    clipTimeMs = 0;
    if (clip != 0 && clip->HasGobAnim())
    {
        this->clip = clip;
    }
    else
    {
        this->clip = 0;
    }
    position.v = pos.v;
    baseOrientation = Quaternion::FromYawPitchRoll(Quaternion::Yaw(orientation), 0.0f, 0.0f);
    currentOrientation = baseOrientation;
    playRate = rate;
    translationScale = 1.0f;
    yawScale = 1.0f;
}

// From src/Animation/0x00A65C80_RootMotion_Init.cpp
// FUNCTION: 0x00A65C80
void RootMotion::Init(const Math::Vector4f *src, const Math::Vector4f *orientation)
{
    position.v = src->v;
    baseOrientation = Quaternion::FromYawPitchRoll(Vector3::ToAngle(*orientation), 0.0f, 0.0f);
    currentOrientation = baseOrientation;
}

// From src/Animation/0x00A65CF0_RootMotion_Reset.cpp
// FUNCTION: 0x00A65CF0
void RootMotion::Reset()
{
    if (clip != 0)
    {
        clipTimeMs = 0;
        clip = 0;
        endTimeMs = 0;
        hasTargetPosition = 0;
        hasTargetYaw = 0;
        runWithoutClip = 0;
    }
}

// From src/Animation/0x00A65D10_RootMotion_SetYawScale.cpp
// FUNCTION: 0x00A65D10
void RootMotion::SetYawScale(float scale)
{
    yawScale = scale;
    const float offset = scale - 1.0;
    if (fabsf(offset) > Math::EPSILON)
    {
        if (clip != 0)
        {
            Quaternion local(0.0f, 0.0f, 0.0f, 1.0f);
            clip->GetGobRotation(clip->GetLengthMs(), &local);
            const float yawOffset = (yawScale - 1.0) * Quaternion::Yaw(&local);
            const float pitchOffset = (yawScale - 1.0) * Quaternion::Pitch(&local);
            const float rollOffset = (yawScale - 1.0) * Quaternion::Roll(local);
            Quaternion q = Quaternion::FromYawPitchRoll(yawOffset, pitchOffset, rollOffset);
            Quaternion m;
            currentOrientation = *Quaternion::Multiply(&m, q, baseOrientation);
        }
    }
    else
    {
        currentOrientation = baseOrientation;
    }
}

// From src/Animation/0x00A65E60_RootMotion_AddRotation.cpp
// FUNCTION: 0x00A65E60
void RootMotion::AddRotation(const Quaternion *rot)
{
    Quaternion tmp;
    baseOrientation = *Quaternion::Multiply(&tmp, *rot, baseOrientation);
    currentOrientation = *Quaternion::Multiply(&tmp, *rot, currentOrientation);
}

// From src/Animation/0x00A65ED0_RootMotion_Update.cpp
// FUNCTION: 0x00A65ED0
bool RootMotion::Update(Math::Vector4f *outPos, Math::Vector4f *outOrient, int dt)
{
    float ratio;
    const float elapsedMs = dt;
    bool result = false;
    const int step = static_cast<int>(playRate * elapsedMs * pauseFactor);
    if (step <= 0)
    {
        return false;
    }

    clipTimeMs += step;
    if (clip != 0 || runWithoutClip != 0)
    {
        if (clipTimeMs < endTimeMs)
        {
            ratio = elapsedMs / (endTimeMs - clipTimeMs);
            if (1.0 < ratio)
            {
                ratio = 1.0f;
            }
            if (hasTargetPosition)
            {
                Math::Vector4f d;
                d.v = SubtractPosition(targetPosition.v, position.v);
                float mag = Vector3::Magnitude(d);
                if (mag > Math::EPSILON)
                {
                    Math::Vector4f temp;
                    d.v = Vector3::Normalized(&temp, &d)->v;
                    float s = mag * ratio;
                    Math::Vector4f scaled;
                    scaled.x = d.x * s;
                    scaled.y = d.y * s;
                    scaled.z = d.z * s;
                    position.v = _mm_add_ps(position.v, scaled.v);
                }
            }
            if (hasTargetYaw)
            {
                Quaternion target = Quaternion::FromYawPitchRoll(targetYaw, 0.0f, 0.0f);
                Quaternion delta;
                {
                    Quaternion conj;
                    Quaternion::Multiply(&delta, target, *baseOrientation.Conjugate(&conj));
                }
                float baseYaw = Quaternion::Yaw(&baseOrientation);
                float deltaYaw = Quaternion::Yaw(&delta);
                if (fabs(deltaYaw) > Math::EPSILON)
                {
                    const float yawStep = deltaYaw * ratio;
                    baseYaw += yawStep;
                    baseOrientation = Quaternion::FromYawPitchRoll(baseYaw, 0.0f, 0.0f);
                }
            }
        }
        if (clip != 0)
        {
            bool wrapped = false;
            if (clipTimeMs > clip->GetLengthMs())
            {
                clipTimeMs = clip->GetLengthMs();
                wrapped = true;
            }

            Quaternion orientation =
                hasTargetYaw ? Quaternion::FromYawPitchRoll(targetYaw, 0.0f, 0.0f) : currentOrientation;
            clip->GetRootTranslation(clipTimeMs, &position, &orientation, translationScale, outPos);
            clip->GetRootRotation(clipTimeMs, &baseOrientation, yawScale, outOrient);
            if (wrapped)
            {
                Reset();
            }
            result = true;
        }
        else
        {
            if (hasTargetPosition)
            {
                outPos->v = position.v;
                result = true;
            }
            if (hasTargetYaw)
            {
                Math::Vector4f extra;
                outOrient->v = baseOrientation.GetYAxis(&extra)->v;
                result = true;
            }
        }
    }
    return result;
}

// From src/Animation/0x00A661E0_RootMotion_Rebase.cpp
// FUNCTION: 0x00A661E0
void RootMotion::Rebase(Math::Vector4f *a, Math::Vector4f *b)
{
    if (clip != 0)
    {
        float s;
        Math::Vector4f v;
        v.x = 0;
        v.y = 0;
        v.z = 0;
        clip->GetGobTranslation(clipTimeMs, &v);
        s = translationScale;
        Math::Vector4f buf;
        Math::Vector4f *r = Quaternion::RotateVector(&buf, &baseOrientation, &v);
        Math::Vector4f d;
        d.x = r->x * s;
        d.y = r->y * s;
        d.z = r->z * s;
        position.v = _mm_sub_ps(a->v, d.v);
    }
}

// the exe folds this empty body with Stub::NoOp (0x005BDCF0)
RootMotion::~RootMotion()
{
}
