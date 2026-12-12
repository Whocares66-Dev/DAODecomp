#pragma once
// OC3Ent::Face::FxQuat: quaternion stored w, x, y, z (16 bytes). The default constructor is the identity: FxBone's
// constructor 0x00A148D0 and FxMasterBoneListEntry's 0x00A18EF0 store 1.0f, 0, 0, 0. FxMasterBoneListEntry 0x00A18D60
// keeps the conjugate of the base bone's rotation (w, -x, -y, -z). FxBone::Serialize writes it with 0x00A1C510.
#include <float.h>
#include <math.h>

namespace OC3Ent
{
namespace Face
{
class FxArchive;

// Real-number helpers of the inline quaternion code (inlined into FacialAnimationPlayer::ApplyPose 0x0084F550:
// the squares are rounded to float one by one and the unit test compares against the double 1.0).
__forceinline float FxSquare(float value)
{
    float squared = (float)(value * value);
    return squared;
}

__forceinline bool FxRealEquality(float a, double b)
{
    float diff = (float)(a - b);
    return diff < FLT_EPSILON && diff > -FLT_EPSILON;
}

class FxQuat
{
  public:
    __forceinline FxQuat() : w(1.0f), x(0.0f), y(0.0f), z(0.0f)
    {
    }
    __forceinline FxQuat(float w, float x, float y, float z) : w(w), x(x), y(y), z(z)
    {
    }

    // Conjugate; equals the inverse for a unit quaternion.
    __forceinline FxQuat GetInverse() const
    {
        return FxQuat(w, -x, -y, -z);
    }

    // Quaternion product; ApplyPose 0x0084F550 inlines it (+0xa39) and the in-place form (+0xad7, +0xd3a).
    __forceinline FxQuat operator*(const FxQuat &other) const
    {
        return FxQuat(w * other.w - x * other.x - y * other.y - z * other.z,
                      w * other.x + x * other.w + y * other.z - z * other.y,
                      w * other.y - x * other.z + y * other.w + z * other.x,
                      w * other.z + x * other.y - y * other.x + z * other.w);
    }

    __forceinline FxQuat &operator*=(const FxQuat &other)
    {
        const FxQuat rhs = other;
        const float oldW = w;
        const float oldX = x;
        const float oldY = y;
        w = oldW * rhs.w - oldX * rhs.x - oldY * rhs.y - z * rhs.z;
        x = oldW * rhs.x + oldX * rhs.w + oldY * rhs.z - z * rhs.y;
        y = oldW * rhs.y - oldX * rhs.z + oldY * rhs.w + z * rhs.x;
        z = oldW * rhs.z + oldX * rhs.y - oldY * rhs.x + z * rhs.w;
        return *this;
    }

    // Scales to unit length; a (near) zero quaternion becomes the identity.
    __forceinline void Normalize()
    {
        float length = FxSquare(w) + FxSquare(x) + FxSquare(y) + FxSquare(z);
        if (!FxRealEquality(length, 1.0))
        {
            length = sqrtf(length);
            if (length < FLT_EPSILON)
            {
                w = 1.0f;
                x = 0.0f;
                y = 0.0f;
                z = 0.0f;
            }
            else
            {
                length = 1.0f / length;
                w *= length;
                x *= length;
                y *= length;
                z *= length;
            }
        }
    }

    float w;
    float x;
    float y;
    float z;
};

FxArchive &operator<<(FxArchive &arc, FxQuat &quat); // 0x00A1C510
} // namespace Face
} // namespace OC3Ent
