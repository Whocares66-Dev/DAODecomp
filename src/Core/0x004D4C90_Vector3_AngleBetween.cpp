// Candidate for 0x004D4C90 Vector3::AngleBetween. Check: python tools/daocheck.py <this file>

#include "Math/Vector3.h"

// FUNCTION: 0x004D4C90
float Vector3::AngleBetween(const Vector3* a, const Vector3* b)
{
    float r = AngleBetweenRadians(a, b);
    return (float)(r * 57.29582595825195);
}
