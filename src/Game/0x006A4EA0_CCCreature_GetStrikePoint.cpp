#include "CCCreature.h"
#include "MeleeRings.h"

// FUNCTION: 0x006A4EA0
Math::Vector4f* CCCreature::GetStrikePoint(Math::Vector4f* out, int from)
{
    MeleeRing* r;
    out->x = position.x;
    out->y = position.y;
    out->z = position.z;
    // the slot's second argument is a pointer (InStrikingReach 0x006A3DC0 passes a position); CCObject.h has it as int
    r = meleeRings.NearestUsableRing((unsigned int*)from);
    if (r) {
        Math::Vector4f t;
        t.x = r->centre.x;
        t.y = r->centre.y;
        t.z = r->centre.z;
        out->v = t.v;
    }
    return out;
}