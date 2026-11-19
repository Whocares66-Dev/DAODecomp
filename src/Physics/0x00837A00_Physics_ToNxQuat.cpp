// Candidate for 0x00837A00 Physics::ToNxQuat. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Physics {
struct Vec3f {
    float x;
    float y;
    float z;
};
struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};
void* __cdecl ToNxQuat(void* out, void* in);
}

// FUNCTION: 0x00837A00
void* __cdecl Physics::ToNxQuat(void* out, void* in)
{
    Physics::Vec3f tmp;
    Physics::Vec4f* dst = (Physics::Vec4f*)out;
    Physics::Vec4f* src = (Physics::Vec4f*)in;
    tmp.x = src->x;
    tmp.y = src->y;
    tmp.z = src->z;
    dst->x = tmp.x;
    dst->y = tmp.y;
    dst->z = tmp.z;
    dst->w = src->w;
    return out;
}
