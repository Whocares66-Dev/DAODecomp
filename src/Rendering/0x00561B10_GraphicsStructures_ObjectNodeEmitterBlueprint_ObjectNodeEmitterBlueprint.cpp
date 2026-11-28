#include <string.h>
#include <windows.h>
#include <xmmintrin.h>
#include "GraphicsStructures/EmitterFlipbook.h"
#include "Math/PointUA4f.h"
#include "Math/Matrix4x4f.h" // verified class header (tools/adopt.py)

namespace std
{
class wstring
{
  public:
    int pad[7];
    wstring();
    wstring(const wchar_t *s);
    ~wstring();
};
template <class T> class vector
{
  public:
    vector()
    {
    }
    vector(unsigned int n);
    ~vector();
    int pad[4];
};
} // namespace std

namespace Math
{
class Vector3f
{
  public:
    float x, y, z;
    Vector3f()
    {
    }
    Vector3f(const Vector3f &v) : x(v.x), y(v.y), z(v.z)
    {
    }
    Vector3f(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    static Vector3f &UnitZ();
    static Vector3f &UnitX();
};
} // namespace Math

// Stub::Vector4One::s_vector 0x00C1E884: an unaligned (1, 1, 1, 1) static with
// an empty destructor (Math::PointUA4f).
__forceinline Math::PointUA4f &Vector4One()
{
    static Math::PointUA4f s_vector(1.0f, 1.0f, 1.0f, 1.0f);
    return s_vector;
}

namespace Vector3
{
class UnitZ
{
  public:
    static int s_guard;
    static Math::Vector3f s_vector;
};
class UnitX
{
  public:
    static int s_guard;
    static Math::Vector3f s_vector;
};
} // namespace Vector3
__forceinline Math::Vector3f &Math::Vector3f::UnitZ()
{
    if (!(Vector3::UnitZ::s_guard & 1))
    {
        Vector3::UnitZ::s_guard |= 1;
        Vector3::UnitZ::s_vector.x = 0;
        Vector3::UnitZ::s_vector.y = 0;
        Vector3::UnitZ::s_vector.z = 1;
    }
    return Vector3::UnitZ::s_vector;
}
__forceinline Math::Vector3f &Math::Vector3f::UnitX()
{
    if (!(Vector3::UnitX::s_guard & 1))
    {
        Vector3::UnitX::s_guard |= 1;
        Vector3::UnitX::s_vector.x = 1;
        Vector3::UnitX::s_vector.y = 0;
        Vector3::UnitX::s_vector.z = 0;
    }
    return Vector3::UnitX::s_vector;
}

namespace ECBase
{
class ECDynArray
{
  public:
    ECDynArray()
    {
    }
    ECDynArray(unsigned int count);
    ~ECDynArray();
    int pad[4];
};
} // namespace ECBase

namespace GraphicsStructures
{
class SpawnVolume;
class ParticleModel;

class EmitterSplatParameters
{
  public:
    EmitterSplatParameters();
    ~EmitterSplatParameters();
    char pad[0x64];
};

class ObjectNodeBlueprint
{
  public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    char pad0[0x2C];
    __declspec(align(16)) Math::Matrix4x4f bindMatrix;
    __declspec(align(16)) Math::Matrix4x4f bindInverseMatrix;
    char pad1[0x70];
};

class ObjectNodeEmitterBlueprint : public ObjectNodeBlueprint
{
  public:
    ObjectNodeEmitterBlueprint();
    virtual ~ObjectNodeEmitterBlueprint();
    unsigned short flags130;
    unsigned char field132;
    char pad0[1];
    std::wstring wsA;
    std::wstring wsB;
    int field16C;
    int field170;
    int field174;
    float f178;
    float f17C;
    volatile float f180;
    volatile float f184;
    float f188;
    float f18C;
    float f190;
    float f194;
    float f198;
    float f19C, f1A0, f1A4, f1A8, f1AC, f1B0, f1B4, f1B8;
    int pad1BC;
    float f1C0, f1C4, f1C8, f1CC, f1D0;
    ECBase::ECDynArray dynA1D4;
    Math::PointUA4f vec1E4;
    volatile float f1F4;
    float f1F8;
    SpawnVolume *spawnVolume;
    EmitterFlipbook flip;
    EmitterSplatParameters splat;
    std::vector<int> physicsBindRules;
    float f280, f284;
    std::wstring wsC;
    float f2A4, f2A8;
    int pad2AC;
    int f2B0;
    unsigned char b2B4;
    char pad2B5[3];
    int f2B8;
    unsigned char b2BC;
    char pad2BD[3];
    ParticleModel *meshParticleModel;
    char pad2C4[0xC];
    Math::Vector3f vec2D0;
    int pad2DC;
    Math::Vector3f vec2E0;
    int pad2EC;
    std::wstring wsD;
};

} // namespace GraphicsStructures

// FUNCTION: 0x00561B10
GraphicsStructures::ObjectNodeEmitterBlueprint::ObjectNodeEmitterBlueprint()
    : field16C(0), field170(0), f178(0), f17C(0), f180(0), f184((field174 = 0xff, 0)), f188(0), f18C(0), f190(0),
      f194(0), f198(0), f19C(0), f1A0(0), f1A4(0), f1A8(0), f1AC(0), f1B0(0), f1B4(0), f1B8(0), f1C0(0), f1C4(0),
      f1C8(0), f1CC(0), f1D0(0), dynA1D4(0), vec1E4(Vector4One()), f1F4(1), f1F8(1), spawnVolume(0),
      physicsBindRules(0), f280(0), f284(-1), f2A4(0), f2A8(0), f2B0(0), b2B4(0), f2B8(0), b2BC(0),
      meshParticleModel(0), vec2D0(Math::Vector3f::UnitZ()), vec2E0(Math::Vector3f::UnitX())
{
    Math::Matrix4x4f *id = (Math::Matrix4x4f *)Math::Matrix4x4f::GetIdentity();
    *(__m128 *)&this->bindMatrix.row0 = *(__m128 *)&id->row0;
    *(__m128 *)&this->bindMatrix.row1 = *(__m128 *)&id->row1;
    *(__m128 *)&this->bindMatrix.row2 = *(__m128 *)&id->row2;
    *(__m128 *)&this->bindMatrix.row3 = *(__m128 *)&id->row3;
    id = (Math::Matrix4x4f *)Math::Matrix4x4f::GetIdentity();
    *(__m128 *)&this->bindInverseMatrix.row0 = *(__m128 *)&id->row0;
    *(__m128 *)&this->bindInverseMatrix.row1 = *(__m128 *)&id->row1;
    *(__m128 *)&this->bindInverseMatrix.row2 = *(__m128 *)&id->row2;
    *(__m128 *)&this->bindInverseMatrix.row3 = *(__m128 *)&id->row3;
    memset(&this->flags130, 0, 3);
}
