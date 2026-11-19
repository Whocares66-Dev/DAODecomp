namespace Physics {
struct NxVec3 {
    float x, y, z;
    NxVec3() {}
    NxVec3(float a, float b, float c) : x(a), y(b), z(c) {}
};
NxVec3 ToNxVec3FromDoubles(const double* src);
}

// FUNCTION: 0x00837A80
Physics::NxVec3 Physics::ToNxVec3FromDoubles(const double* src)
{
    return NxVec3((float)src[0], (float)src[1], (float)src[2]);
}
