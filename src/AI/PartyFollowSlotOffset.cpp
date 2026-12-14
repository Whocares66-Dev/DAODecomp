#include "PCH/AIPCH.h"
#include "PartyFollow.h"
#include "Math/Vector3.h"
#include "Math/Vector3Normalized.h"
#include "Quaternion.h"
#include <math.h>
#include <xmmintrin.h>

// FUNCTION: 0x00A38A40
Math::Vector4f PartyFollow::FormationRow::SlotOffsetLocation(const Math::Vector4f &leaderPos,
                                                             const Math::Vector4f &leaderDir)
{
    Math::Vector4f result;
    result.x = leaderPos.x;
    result.y = leaderPos.y;
    result.z = leaderPos.z;
    Math::Vector4f rot;
    Math::Vector4f nrm;
    Math::Vector4f *n;
    {
        Math::Vector4f tmp(x, y, z);
        n = Vector3::Normalized(&nrm, &tmp);
    }
    Quaternion::RotateVector(&rot, &Quaternion::FromYawPitchRoll(Vector3::ToAngle(leaderDir), 0.0f, 0.0f), n);
    {
        Math::Vector4f buf;
        buf.x = x;
        buf.y = y;
        buf.z = z;
        float sum = buf.x * buf.x + buf.y * buf.y + buf.z * buf.z;
        float len = sqrt(sum);
        __m128 o = result.v;
        buf.x = rot.x * len;
        buf.y = rot.y * len;
        buf.z = rot.z * len;
        result.v = _mm_add_ps(o, buf.v);
    }
    return result;
}
