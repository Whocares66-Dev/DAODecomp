#include <xmmintrin.h>
#include <intrin.h>

namespace Math {

struct Matrix4x4f {
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
    float* InverseRigid(float* out);
    static void FromQuaternionTranslation(Matrix4x4f* out, const float* q, const float* t);
};

struct Vector4f {
    float x, y, z, w;
};

}

class Quaternion {
public:
    float x, y, z, w;
    static Quaternion Multiply(const Quaternion& a, const Quaternion& b);
    static float* RotateVector(float* out, const float* q, const float* v);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {

template<class T>
class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    static T s_default;
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& operator[](unsigned n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return first[n];
    }
    T& At(unsigned index) {
        if (index < size()) {
            return (*this)[index];
        }
        return s_default;
    }
};

}

namespace GraphicsStructures {

struct IMemoryFootprintData {
    float field0_0x0;
    float field1_0x4;
    float field2_0x8;
    float field3_0xc;
};

class ObjectNodeBlueprint {
public:
    virtual ~ObjectNodeBlueprint();

    void ComputeBindMatrices(const float* parentRotation4, const float* parentPosition4);

    IMemoryFootprintData IMemoryFootprint_data;
    char pad1[0x20 - 0x14];
    Math::Vector4f translation;
    Math::Vector4f scale;
    Math::Matrix4x4f bindMatrix;
    Math::Matrix4x4f bindInverseMatrix;
    int pad2[0x38 / 4];
    ECBase::ECDynArray<ObjectNodeBlueprint*> children;
};

}

// FUNCTION: 0x005718A0
void GraphicsStructures::ObjectNodeBlueprint::ComputeBindMatrices(const float* parentRotation4, const float* parentPosition4)
{
    Quaternion local_80 = Quaternion::Multiply(*(const Quaternion*)parentRotation4, *(const Quaternion*)&IMemoryFootprint_data);
    Math::Vector4f local_70;
    Math::Vector4f local_60;

    float* pfVar4 = Quaternion::RotateVector((float*)&local_60, parentRotation4, (const float*)&translation);
    __m128 rot = *(__m128*)pfVar4;
    __m128 pos = *(__m128*)parentPosition4;
    *(__m128*)&local_70 = _mm_add_ps(pos, rot);
    Math::Matrix4x4f::FromQuaternionTranslation(&bindMatrix, (const float*)&local_80, (const float*)&local_70);
    Math::Matrix4x4f local_50;
    float* inv = bindMatrix.InverseRigid((float*)&local_50);

    *(__m128*)&bindInverseMatrix.m00 = *(__m128*)&inv[0];
    *(__m128*)&bindInverseMatrix.m10 = *(__m128*)&inv[4];
    *(__m128*)&bindInverseMatrix.m20 = *(__m128*)&inv[8];
    *(__m128*)&bindInverseMatrix.m30 = *(__m128*)&inv[12];

    unsigned n = children.size();
    for (unsigned i = 0; i < n; i++) {
        children.At(i)->ComputeBindMatrices((const float*)&local_80, (const float*)&local_70);
    }
}
