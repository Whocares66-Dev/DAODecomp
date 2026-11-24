// Candidate for 0x004EE570 Vector3::ToAngle. Check: python tools/daocheck.py <this file>
#include <math.h>

#include "Math/Vector3.h"

// FUNCTION: 0x004EE570
float Vector3::ToAngle(const Vector3& v)
{
    float a = (float)atan2(-v.x, v.y);
    return (float)(a * 57.29582595825195);
}
