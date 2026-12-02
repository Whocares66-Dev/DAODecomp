#pragma once
// OC3Ent::Face::FxVec3: three floats x, y, z (12 bytes). FxBone holds its translation (+0x8) and scale (+0x24) in it;
// FxBone's constructor 0x00A14910 takes them by reference and FxBone::Serialize writes them with 0x00A1C540.
// FxMasterBoneListEntry 0x00A18F60 stores pose translation/scale as the difference to the base bone.

namespace OC3Ent
{
namespace Face
{
class FxArchive;

class FxVec3
{
  public:
    __forceinline FxVec3()
    {
    }
    __forceinline FxVec3(float x, float y, float z) : x(x), y(y), z(z)
    {
    }

    __forceinline FxVec3 operator-(const FxVec3 &other) const
    {
        return FxVec3(x - other.x, y - other.y, z - other.z);
    }
    __forceinline FxVec3 operator*(float factor) const
    {
        return FxVec3(x * factor, y * factor, z * factor);
    }
    __forceinline FxVec3 &operator+=(const FxVec3 &other)
    {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

FxArchive &operator<<(FxArchive &arc, FxVec3 &vector); // 0x00A1C540
} // namespace Face
} // namespace OC3Ent
