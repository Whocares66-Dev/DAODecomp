#pragma once
#include "Math/Vector3.h"

// Scale only xyz. Leave the destination's w component unchanged.
template <class V> inline V *Vector3::Scale3(V *out, const V *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
    return out;
}
