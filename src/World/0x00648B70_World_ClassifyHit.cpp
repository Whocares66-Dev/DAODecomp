#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
class World {
public:
    class __declspec(align(16)) HitResult {
    public:
        float unk0, unk4, unk8;
        int unkC, unk10, unk14;
        char unk18;
        int unk1C;
        int unk20[4];
        HitResult();
    };
    static void __stdcall ClassifyHit(HitResult*, Math::CollisionOutputParameter*);
};
__forceinline bool bit(unsigned int f, unsigned int n) { return ((f >> n) & 1) ? true : false; }
// FUNCTION: 0x00648B70
void __stdcall World::ClassifyHit(HitResult* out, Math::CollisionOutputParameter* hit)
{
    unsigned int f = hit->i20;
    if (!(f & 3) && !(f & 0x20000) && !bit(f, 2)) {
        if (bit(f, 5) || bit(f, 3)) out->unk10 = 1;
    } else if (hit->i28 != -1) {
        out->unk10 = 2;
        out->unk14 = hit->i28;
    }
}
