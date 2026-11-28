#pragma once
#include "Math/Vector3Decl.h"

inline const Vector3 &Vector3::Zero()
{
    static Vector3 s_vector(0.0f, 0.0f, 0.0f);
    return s_vector;
}
