// The shared header lacks this nonvirtual lookup. Keep At and add the
// declaration beside it until the shared header includes both methods.
#define At(index) At(index); MeleeRing* NearestUsableRing(unsigned int* point)
#include "MeleeRings.h"
#undef At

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
    MeleeRing* r;
    out->x = x;
    out->y = y;
    out->z = z;
    r = meleeRings.NearestUsableRing(p);
    if (r) {
        Vec4f t;
        t.x = r->position.x;
        t.y = r->position.y;
        t.z = r->position.z;
        *(__m128*)out = *(__m128*)&t;
    }
    return out;
}
