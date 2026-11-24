// Candidate for 0x00451990 Vector3::Magnitude. Check: python tools/daocheck.py <this file>
#include <math.h>

#include "Math/Vector3.h"

// FUNCTION: 0x00451990
float Vector3::Magnitude(const Vector3& v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}
