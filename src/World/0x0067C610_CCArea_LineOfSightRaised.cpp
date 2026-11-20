#include <xmmintrin.h>
#include <math.h>

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
    __forceinline Vec4 operator-(const Vec4& o) const {
        Vec4 r;
        *(__m128*)&r.x = _mm_sub_ps(*(__m128*)&x, *(__m128*)&o.x);
        return r;
    }
};

struct Vec3 {
    float x, y, z;
};

class CCArea {
public:
    int pad0[0x584 / 4];
    void* creatureTree;
    int pad1[(0x5A8 - 0x588) / 4];
    int unk5A8[(0x5E0 - 0x5A8) / 4];

    bool LineOfSight(Vec3* from, Vec3* to, Vec4* out, int mask, unsigned int flags);
    bool LineOfSightRaised(float* from, float* to, int mask, float fromRaise, float toRaise, unsigned int flags);
};

// FUNCTION: 0x0067C610
bool CCArea::LineOfSightRaised(float* from, float* to, int mask, float fromRaise, float toRaise, unsigned int flags)
{
    Vec4 out;
    volatile Vec4 b;
    volatile Vec4 a;
    out.x = 0.0f;
    out.y = 0.0f;
    out.z = 0.0f;
    a.x = from[0];
    a.y = from[1];
    a.z = from[2];
    a.z += fromRaise;
    b.x = to[0];
    b.y = to[1];
    b.z = to[2];
    b.z += toRaise;
    bool hit = LineOfSight((Vec3*)&a, (Vec3*)&b, &out, mask, flags);
    out = out - *(Vec4*)to;
    float d = out.x * out.x + out.y * out.y + out.z * out.z;
    float dist = (float)sqrt((double)d);
    bool r = hit | ((double)dist < 0.10000000149011612);
    return r;
}
