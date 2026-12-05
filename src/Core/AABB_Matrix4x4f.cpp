// The original translation unit of the object 0x00451B30..0x00451C60 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/Matrix4x4f.h"
#include "Endian.h"
#include "Math/Vector3f.h"

__declspec(align(16)) extern const float g_zeroMatrix4x4[16];

// The original object 0x004D3360..0x004D4210 (tools/tu_map.py;
// dev/2026-11-24-tu-restore-2.md): Math::Matrix4x4f members with Gff4's two
// matrix byte-swappers, in the exe's order. Its STL COMDATs
// (basic_ostream::flush, sentry) come from the headers.

// Take the address of the header's inline copy assignment to emit its COMDAT.
typedef Math::Matrix4x4f &(Math::Matrix4x4f::*MatrixCopyAssignment)(const Math::Matrix4x4f &);

#include "Math/Vector3.h"
#include "Math/AABB.h"
#include <limits>

// FUNCTION: 0x00451B30 Math::Matrix4x4f::operator=
extern __declspec(selectany) const MatrixCopyAssignment g_matrix4x4fCopyAssignmentEntry = &Math::Matrix4x4f::operator=;

// From src/Core/0x00451B60_Math_Matrix4x4f_Multiply.cpp
// FUNCTION: 0x00451B60
Math::Matrix4x4f *__cdecl Math::Matrix4x4f::Multiply(Matrix4x4f *out, Matrix4x4f *a, Matrix4x4f *b)
{
    int d = (int)out - (int)a;
    const __m128 *pa = (const __m128 *)a;
    const __m128 *pb = (const __m128 *)b;
    for (int i = 0; i < 4; ++i)
    {
        __m128 *po = (__m128 *)((char *)out + ((char *)pa - (char *)a));
        *po = _mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0x00), pb[0]);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0x55), pb[1]), *po);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0xaa), pb[2]), *po);
        *po = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(*pa, *pa, 0xff), pb[3]), *po);
        pa = pa + 1;
    }
    return out;
}

// From src/Core/0x00451C10_Math_AABB_AABB.cpp
// Emit the shared inline constructor for independent byte verification.
// FUNCTION: 0x00451C10 Math::AABB::AABB

#pragma inline_depth(0)

void ConstructAABB(Math::AABB *out)
{
    out->Math::AABB::AABB();
}

#pragma inline_depth()

extern __declspec(selectany) Math::AABB &(Math::AABB::*const g_emit_AABB_assign)(const Math::AABB &) =
    &Math::AABB::operator=;

float Math::AABB::s_infinity = std::numeric_limits<float>::infinity();
