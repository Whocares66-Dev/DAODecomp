#include <xmmintrin.h>
#include <intrin.h>
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
// Quaternion.h also declares Vector4f; keep its unused variant separate.
#include "Quaternion.h"
#include "Graphics/IMemoryFootprint.h"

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

// RTTI: ObjectNodeBlueprint derives from Graphics::IMemoryFootprint, whose vfptr is at 0; its own data starts at 4
class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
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

    Vector3* pfVar4 = Quaternion::RotateVector((Vector3*)&local_60, (const Quaternion*)parentRotation4, (const Vector3*)&translation);
    __m128 rot = *(__m128*)pfVar4;
    __m128 pos = *(__m128*)parentPosition4;
    *(__m128*)&local_70 = _mm_add_ps(pos, rot);
    Math::Matrix4x4f::FromQuaternionTranslation((float*)&bindMatrix, (float*)&local_80, (float*)&local_70);
    struct { Math::Vector4f row0, row1, row2, row3; } local_50;
    float* inv = bindMatrix.InverseRigid((float*)&local_50);

    *(__m128*)&bindInverseMatrix.row0 = *(__m128*)&inv[0];
    *(__m128*)&bindInverseMatrix.row1 = *(__m128*)&inv[4];
    *(__m128*)&bindInverseMatrix.row2 = *(__m128*)&inv[8];
    *(__m128*)&bindInverseMatrix.row3 = *(__m128*)&inv[12];

    unsigned n = children.size();
    for (unsigned i = 0; i < n; i++) {
        children.At(i)->ComputeBindMatrices((const float*)&local_80, (const float*)&local_70);
    }
}
