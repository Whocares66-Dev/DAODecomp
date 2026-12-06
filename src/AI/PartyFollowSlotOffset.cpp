#include "PCH/AIPCH.h"
#include "PartyFollow.h"
#include "AnimClip.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Quaternion.h"
#include <math.h>
#include <xmmintrin.h>

// Note: `this` (ECX) at runtime is a 4-float formation row (e.g. s_walkFormation[slot]), not a PartyFollow instance.
// FUNCTION: 0x00A38A40
Math::Vector4f PartyFollow::SlotOffsetLocation(const Math::Vector4f &leaderPos, const Math::Vector4f &leaderDir)
{
    const float *offset = slotLength;
    Math::Vector4f result;
    Math::Vector4f *out = &result;
    out->x = leaderPos.x;
    out->y = leaderPos.y;
    out->z = leaderPos.z;
    Math::Vector4f rot;
    Math::Vector4f nrm;
    Vector3 *__restrict n;
    {
        Math::Vector4f tmp(offset[0], offset[1], offset[2]);
        n = Vector3::Normalized((Vector3 *)&nrm, reinterpret_cast<const Vector3 *>(&tmp));
    }
    Quaternion::RotateVector(
        (Vector3 *)&rot,
        &Quaternion::FromYawPitchRoll(Vector3::ToAngle(*reinterpret_cast<const Vector3 *>(&leaderDir)), 0.0f, 0.0f), n);
    {
        Math::Vector4f buf;
        buf.x = offset[0];
        buf.y = offset[1];
        buf.z = offset[2];
        float sum = buf.x * buf.x + buf.y * buf.y + buf.z * buf.z;
        float len = (float)sqrt(sum);
        __m128 o = out->v;
        buf.x = rot.x * len;
        buf.y = rot.y * len;
        buf.z = rot.z * len;
        out->v = _mm_add_ps(o, buf.v);
    }
    return result;
}

// FUNCTION: 0x00A38B50
AnimClip::~AnimClip()
{
}
