#include "RootMotion.h"

extern const float DAT_00B59720;

// Update 0x00A65ED0 loads position before targetPosition (two movaps): the
// arguments are evaluated right to left into the by-value parameters, and
// reading them through pointer locals keeps that order (read directly, or
// through an inline `*(__m128 *)&target` cast, the loads swap: score 5).
static __forceinline __m128 SubtractPosition(__m128 target, __m128 start)
{
    const __m128 *targetValue = &target;
    const __m128 *startValue = &start;
    return _mm_sub_ps(*targetValue, *startValue);
}

// From src/Animation/0x00A65B70_RootMotion_RootMotion.cpp
// FUNCTION: 0x00A65B70
RootMotion::RootMotion() : position(0.0f, 0.0f, 0.0f), baseOrientation(0.0f, 0.0f, 0.0f, 1.0f)
{
    currentOrientation.w = 1.0f;
    currentOrientation.x = 0.0f;
    currentOrientation.y = 0.0f;
    currentOrientation.z = 0.0f;
    playRate = 0.0f;
    *(volatile int *)&clipTimeMs = 0;
    *(volatile float *)&translationScale = 1.0f;
    *(AnimClip *volatile *)&clip = 0;
    *(volatile float *)&yawScale = 1.0f;
    targetPosition.x = 0.0f;
    targetPosition.y = 0.0f;
    targetPosition.z = 0.0f;
    targetYaw = 0.0f;
    *(volatile int *)&endTimeMs = 0;
    *(volatile unsigned char *)&hasTargetPosition = 0;
    *(volatile unsigned char *)&hasTargetYaw = 0;
    *(volatile unsigned char *)&runWithoutClip = 0;
    pauseFactor = 1.0f;
}

// From src/Animation/0x00A65BD0_RootMotion_Start.cpp
// FUNCTION: 0x00A65BD0
void RootMotion::Start(void *clip, void *pos, void *orientation, float rate)
{
    clipTimeMs = 0;
    if (clip != 0 && ((AnimClip *)clip)->HasGobAnim())
    {
        this->clip = (AnimClip *)clip;
    }
    else
    {
        this->clip = 0;
    }
    *(__m128 *)&position = *(__m128 *)pos;
    Math::Vector4f tmp;
    Math::Vector4f *r = (Math::Vector4f *)Quaternion::FromYawPitchRoll(
        (Quaternion *)&tmp, Quaternion::Yaw((Quaternion *)orientation), 0.0f, 0.0f);
    baseOrientation.x = r->x;
    baseOrientation.y = r->y;
    baseOrientation.z = r->z;
    baseOrientation.w = r->w;
    currentOrientation.x = baseOrientation.x;
    currentOrientation.y = baseOrientation.y;
    currentOrientation.z = baseOrientation.z;
    currentOrientation.w = baseOrientation.w;
    playRate = rate;
    translationScale = 1.0f;
    yawScale = 1.0f;
}

// From src/Animation/0x00A65C80_RootMotion_Init.cpp
// FUNCTION: 0x00A65C80
void RootMotion::Init(const Math::Vector4f *src, const Vector3 *v)
{
    *(__m128 *)&position = *(const __m128 *)src;
    Math::Vector4f q;
    Math::Vector4f *p =
        (Math::Vector4f *)Quaternion::FromYawPitchRoll((Quaternion *)&q, Vector3::ToAngle(*v), 0.0f, 0.0f);
    baseOrientation.x = p->x;
    baseOrientation.y = p->y;
    baseOrientation.z = p->z;
    baseOrientation.w = p->w;
    currentOrientation.x = baseOrientation.x;
    currentOrientation.y = baseOrientation.y;
    currentOrientation.z = baseOrientation.z;
    currentOrientation.w = baseOrientation.w;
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
    scale = (float)(scale - 1.0);
    scale = (float)fabs(scale);
    if (scale > 1e-6f)
    {
        if (clip != 0)
        {
            Quaternion local;
            local.x = 0.0f;
            local.y = 0.0f;
            local.z = 0.0f;
            local.w = 1.0f;
            clip->GetGobRotation(clip->GetLengthMs(), &local);
            float yawT = (float)((yawScale - 1.0) * Quaternion::Yaw(&local));
            float pitchT = (float)((yawScale - 1.0) * Quaternion::Pitch(&local));
            float rollT = (float)((yawScale - 1.0) * Quaternion::Roll(local));
            Quaternion q;
            Quaternion::FromYawPitchRoll(&q, yawT, pitchT, rollT);
            Quaternion m;
            Math::Vector4f *p = (Math::Vector4f *)Quaternion::Multiply(&m, q, *(const Quaternion *)&baseOrientation);
            currentOrientation.x = p->x;
            currentOrientation.y = p->y;
            currentOrientation.z = p->z;
            currentOrientation.w = p->w;
        }
    }
    else
    {
        currentOrientation.x = baseOrientation.x;
        currentOrientation.y = baseOrientation.y;
        currentOrientation.z = baseOrientation.z;
        currentOrientation.w = baseOrientation.w;
    }
}

// From src/Animation/0x00A65E60_RootMotion_AddRotation.cpp
// FUNCTION: 0x00A65E60
void RootMotion::AddRotation(const Math::Vector4f *rot)
{
    Quaternion tmp;
    Math::Vector4f *dst = &baseOrientation;
    Math::Vector4f *p =
        (Math::Vector4f *)Quaternion::Multiply(&tmp, *(const Quaternion *)rot, *(const Quaternion *)dst);
    dst->x = p->x;
    dst->y = p->y;
    dst->z = p->z;
    dst->w = p->w;
    dst = &currentOrientation;
    p = (Math::Vector4f *)Quaternion::Multiply(&tmp, *(const Quaternion *)rot, *(const Quaternion *)dst);
    dst->x = p->x;
    dst->y = p->y;
    dst->z = p->z;
    dst->w = p->w;
}

// From src/Animation/0x00A65ED0_RootMotion_Update.cpp
// FUNCTION: 0x00A65ED0
bool RootMotion::Update(Math::Vector4f *outPos, Math::Vector4f *outOrient, int dt)
{
    __declspec(align(16)) Math::Vector4f d, temp, extra;
    Math::Vector4f *posOut = outPos;
    Math::Vector4f *oriOut = outOrient;
    float ratio;
    float t = (float)dt;
    volatile int zero = 0;
    bool result = false;
    int step = (int)(playRate * t * pauseFactor);
    if (!(step > 0))
    {
        return false;
    }

    clipTimeMs += step;
    if (clip != 0 || runWithoutClip != 0)
    {
        if (clipTimeMs < endTimeMs)
        {
            ratio = (float)(t / (float)(endTimeMs - clipTimeMs));
            if (1.0 < ratio)
            {
                ratio = 1.0f;
            }
            if (hasTargetPosition)
            {

                d.v = SubtractPosition(targetPosition.v, position.v);
                float mag = Vector3::Magnitude(*(Vector3 *)&d);
                if (mag > 0.000001f)
                {

                    Math::Vector4f *nn = (Math::Vector4f *)Vector3::Normalized((Vector3 *)&temp, (const Vector3 *)&d);

                    *(__m128 *)&d = *(__m128 *)nn;
                    float s = mag * ratio;

                    temp.x = d.x * s;
                    temp.y = d.y * s;
                    temp.z = d.z * s;
                    *(__m128 *)&position = _mm_add_ps(*(__m128 *)&position, *(__m128 *)&temp);
                }
            }
            if (hasTargetYaw)
            {

                Quaternion::FromYawPitchRoll((Quaternion *)&temp, targetYaw, 0.0f, 0.0f);
                Quaternion *orientation = (Quaternion *)&baseOrientation;
                Quaternion *conj = orientation->Conjugate((Quaternion *)&extra);
                Quaternion::Multiply((Quaternion *)&d, *(Quaternion *)&temp, *conj);
                float fVar8 = Quaternion::Yaw(orientation);
                float fVar9 = Quaternion::Yaw((Quaternion *)&d);
                if ((float)fabs(fVar9) > 0.000001f)
                {
                    Math::Vector4f *p = (Math::Vector4f *)Quaternion::FromYawPitchRoll(
                        (Quaternion *)&extra, (float)(fVar9 * ratio) + fVar8, 0.0f, 0.0f);
                    orientation->x = p->x;
                    orientation->y = p->y;
                    orientation->z = p->z;
                    orientation->w = p->w;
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

            Math::Vector4f *src;
            if (hasTargetYaw)
            {
                src = (Math::Vector4f *)Quaternion::FromYawPitchRoll((Quaternion *)&extra, targetYaw, 0.0f, 0.0f);
            }
            else
            {
                src = &currentOrientation;
            }
            d.x = src->x;
            d.y = src->y;
            d.z = src->z;
            d.w = src->w;
            clip->GetRootTranslation(clipTimeMs, &position, (const Quaternion *)&d, translationScale, posOut);
            clip->GetRootRotation(clipTimeMs, &baseOrientation, yawScale, oriOut);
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
                *(__m128 *)posOut = *(__m128 *)&position;
                result = true;
            }
            if (hasTargetYaw)
            {
                typedef Vector3 *(Quaternion::*GetYAxisRetFn)(Vector3 *);
                const GetYAxisRetFn getYAxis =
                    reinterpret_cast<GetYAxisRetFn>(static_cast<void (Quaternion::*)(float *)>(&Quaternion::GetYAxis));
                Vector3 *r = (((Quaternion *)&baseOrientation)->*getYAxis)((Vector3 *)&extra);
                *(__m128 *)oriOut = *(__m128 *)r;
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
        clip->GetGobTranslation(clipTimeMs, reinterpret_cast<Vector3 *>(&v));
        s = translationScale;
        Math::Vector4f buf;
        Math::Vector4f *r = (Math::Vector4f *)Quaternion::RotateVector(
            (Vector3 *)&buf, (const Quaternion *)&baseOrientation, (const Vector3 *)&v);
        Math::Vector4f d;
        d.x = r->x * s;
        d.y = r->y * s;
        d.z = r->z * s;
        *(__m128 *)&position = _mm_sub_ps(*(__m128 *)a, *(__m128 *)&d);
    }
}

// the exe folds this empty body with Stub::NoOp (0x005BDCF0)
RootMotion::~RootMotion()
{
}
