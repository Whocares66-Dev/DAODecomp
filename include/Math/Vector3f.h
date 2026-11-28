#pragma once
// Vector3f: a 16-aligned 3-vector, 16 bytes. Its default constructor zeroes x,
// y and z. The name is INFERRED: nothing in the exe names the type
// (dev/2026-11-23-math-types.md).
// - Its constructor is out of line at 0x00451950 (fldz into x, y, z; nothing to
// the fourth float). All 11 references
//   pass it to the vector constructor iterator with element size 0x10. Callers:
//   GraphicsStructures::Array<Vector3f>:: operator= 0x00A59E50 and SetCapacity
//   0x0053F150, ECBase::ECStaticArray<Vector3f> 0x0074BF00, CCTrigger,
//   GeodesicSphere and others.
// - Members built (0, 0, 0) inline are not evidence of this type: Vector4f(0,
// 0, 0) gives the same bytes.
// - Whether the plain Vector3 is this type, or a 12-byte one whose constructor
// folded here, is open.

#include <xmmintrin.h>
#include "Math/Vector3.h"

struct __declspec(align(16)) Vector3f
{
    union {
        struct
        {
            float x, y, z;
        };
        __m128 simd;
    };

    static __forceinline const Vector3f &Zero()
    {
        static Vector3f s_vector;
        return s_vector;
    }
    // From a Vector3: ObjectNode's constructor builds its 16-aligned
    // unk120/unk130 from Vector3::Zero()'s static.
    __forceinline Vector3f(const Vector3 &v) : x(v.x), y(v.y), z(v.z)
    {
    }
    __forceinline Vector3f(const Vector3f &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    __forceinline Vector3f()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    } // 0x00451950 out of line
};
