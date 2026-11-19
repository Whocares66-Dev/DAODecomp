#include <xmmintrin.h>

__declspec(align(16)) struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

class MeleeRings {
public:
    Vec4f* NearestUsableRing(unsigned int* p);
};

class CCCreature {
public:
    int pad0[0x48];
    float x;
    float y;
    float z;
    int pad1[(0xB44 - 0x12C) / 4];
    MeleeRings meleeRings;
    Vec4f* GetStrikePoint(Vec4f* out, unsigned int* p);
};

// FUNCTION: 0x006A4EA0
Vec4f* CCCreature::GetStrikePoint(Vec4f* out, unsigned int* p)
{
    Vec4f* r;
    out->x = x;
    out->y = y;
    out->z = z;
    r = meleeRings.NearestUsableRing(p);
    if (r) {
        Vec4f t;
        t.x = r->x;
        t.y = r->y;
        t.z = r->z;
        *(__m128*)out = *(__m128*)&t;
    }
    return out;
}
