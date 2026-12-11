#pragma once
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"

// GOG 0x00451A30. Both forms write only xyz. Callers such as Swing (0x007A87C0)
// and GrowBoundsByInstance (0x00532120) rely on VC8 seeing the out-of-line body.
template <class V> static __forceinline V *NormalizeXYZ(V *__restrict out, const V *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    // Share the pooled constant with the by-value overloads in ShadowMaps.
    if (lenSq <= 0.000001f)
    {
        const Vector3f *u = &Vector3f::UnitX();
        out->x = u->x;
        out->y = u->y;
        out->z = u->z;
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
    return out;
}

inline Vector3 *Vector3::Normalized(Vector3 *__restrict out, const Vector3 *v)
{
    return NormalizeXYZ(out, v);
}

inline Math::Vector4f *Vector3::Normalized(Math::Vector4f *__restrict out, const Math::Vector4f *v)
{
    return NormalizeXYZ(out, v);
}
