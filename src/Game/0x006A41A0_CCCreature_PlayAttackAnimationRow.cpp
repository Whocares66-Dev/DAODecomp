// Candidate for 0x006A41A0 CCCreature::PlayAttackAnimationRow.

#include "CCObject.h"
#include "CCCreature.h"
class CCCombatData {
public:
    char pad0[0x64];
    int attackDuration;  // 0x64
};

class Animation {
public:
    int BlendLength(int lengthMs, float x);
};



// FUNCTION: 0x006A41A0
int CCCreature::PlayAttackAnimationRow(int row)
{
    Animation* anim = (Animation*)this;
    if (!HasAnimation(row))
    {
        row = 0x6b;
    }
    float speed = 1.0f;
    int blend;
    int lengthMs = AnimationLength(row);
    blend = anim->BlendLength(lengthMs, -2.0f);
    CCCombatData* cd = combatData;
    if (cd != 0)
    {
        int dur = cd->attackDuration;
        if (dur > 0)
        {
            blend = anim->BlendLength(dur, -2.0f);
            int diff = lengthMs - blend;
            lengthMs = blend + dur;
            speed = (float)diff / (float)dur;
        }
    }
    Play(row, speed, (float)(1000.0 / (float)blend), 1);
    return lengthMs - blend;
}
