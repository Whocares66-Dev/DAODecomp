// Candidate for 0x006A0710 CCCreature::ReloadHeldItemModels.

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class AnimBase;

class AnimBaseWield {
public:
    void UnloadWeapons();
};

class AnimBase {
public:
    int pad0[0x10 / 4];
    unsigned char flags10;  // 0x10
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects[sizeof(SEffectsHolder) / sizeof(int)];  // abstract subobject at 0x070
    void ReloadHeldItemModels();
};

// FUNCTION: 0x006A0710
void CCCreature::ReloadHeldItemModels()
{
    AnimBase* anim = reinterpret_cast<AnimBase*>(reinterpret_cast<SEffectsHolder*>(effects)->GetAnimation());
    if (anim != 0)
    {
        if (anim->flags10 & 2)
        {
            ((AnimBaseWield*)anim)->UnloadWeapons();
        }
    }
}
