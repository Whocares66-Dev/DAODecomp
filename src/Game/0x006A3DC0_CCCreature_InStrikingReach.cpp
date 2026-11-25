// Candidate for 0x006A3DC0 CCCreature::InStrikingReach.

#include "CCCreature.h"
#include <math.h>
#include <xmmintrin.h>

// FUNCTION: 0x006A3DC0
bool CCCreature::InStrikingReach(CCObject* target)
{
    bool result = true;
    if (target->objectType == 6)
    {
        float reach = (float)(CCObject::PersonalSpaces((int*)this, (int*)target) + 1.2000000476837158);
        Math::Vector4f out;
        target->GetStrikePoint(&out, (int)&position);
        out.v = _mm_sub_ps(position.v, out.v);
        float zero = 0.0f;
        float d = out.y * out.y + out.x * out.x + zero * zero;
        d = sqrtf(d);
        if (d > (float)(reach + 1.0))
        {
            result = false;
        }
    }
    return result;
}