#pragma once
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"

// GOG 0x00451A30. Both forms write only xyz. Callers such as Swing (0x007A87C0)
// and GrowBoundsByInstance (0x00532120) rely on VC8 seeing the out-of-line body.
template <class V> static __forceinline V *NormalizeXYZ(V *out, const V *v)
{
    const float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    // Share the pooled constant with the by-value overloads in ShadowMaps.
    if (lenSq <= 0.000001f)
    {
        const Vector3f &axis = Vector3f::UnitX();
        out->x = axis.x;
        out->y = axis.y;
        out->z = axis.z;
        return out;
    }
    const float inverseLength = 1.0f / sqrtf(lenSq);
    out->x = v->x * inverseLength;
    out->y = v->y * inverseLength;
    out->z = v->z * inverseLength;
    return out;
}

inline Math::Vector4f *Vector3::Normalized(Math::Vector4f *__restrict out, const Math::Vector4f *v)
{
    return NormalizeXYZ(out, v);
}
