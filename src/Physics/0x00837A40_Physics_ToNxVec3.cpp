struct Vec3 { float x, y, z; };
struct NxVec3 {
    float x, y, z;
    NxVec3() {}
    NxVec3(float a, float b, float c) : x(a), y(b), z(c) {}
};

namespace Physics {
// FUNCTION: 0x00837A40
NxVec3 ToNxVec3(const Vec3& v)
{
    return NxVec3(v.x, v.y, v.z);
}
}
