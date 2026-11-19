// Candidate for 0x00451990 Vector3::Magnitude. Check: python tools/daocheck.py <this file>
#include <math.h>

class Vector3 {
public:
    float x;
    float y;
    float z;
    static float Magnitude(const Vector3& v);
};

// FUNCTION: 0x00451990
float Vector3::Magnitude(const Vector3& v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}
