#include <xmmintrin.h>
#include <intrin.h>
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)
// Quaternion.h also declares Vector4f; keep its unused variant separate.
#include "Quaternion.h"
#include "GraphicsStructures/ObjectNodeBlueprint.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x005718A0
void GraphicsStructures::ObjectNodeBlueprint::ComputeBindMatrices(const float* parentRotation4, const float* parentPosition4)
{
    Quaternion local_80;
    Quaternion::Multiply(&local_80, *(const Quaternion*)parentRotation4, *(const Quaternion*)localRot);
    Math::Vector4f local_70;
    Math::Vector4f local_60;

    Vector3* pfVar4 = Quaternion::RotateVector((Vector3*)&local_60, (const Quaternion*)parentRotation4, (const Vector3*)&translation);
    __m128 rot = *(__m128*)pfVar4;
    __m128 pos = *(__m128*)parentPosition4;
    *(__m128*)&local_70 = _mm_add_ps(pos, rot);
    Math::Matrix4x4f::FromQuaternionTranslation(bindMatrix, (float*)&local_80, (float*)&local_70);
    struct { Math::Vector4f row0, row1, row2, row3; } local_50;
    float* inv = ((Math::Matrix4x4f*)bindMatrix)->InverseRigid((float*)&local_50);

    *(__m128*)&bindInverseMatrix[0] = *(__m128*)&inv[0];
    *(__m128*)&bindInverseMatrix[4] = *(__m128*)&inv[4];
    *(__m128*)&bindInverseMatrix[8] = *(__m128*)&inv[8];
    *(__m128*)&bindInverseMatrix[12] = *(__m128*)&inv[12];

    unsigned n = children.size();
    for (unsigned i = 0; i < n; i++) {
        (*(ObjectNodeBlueprint**)children.GetOrDefault(i))->ComputeBindMatrices((const float*)&local_80, (const float*)&local_70);
    }
}
