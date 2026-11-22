// Candidate for 0x006A0730 CCCreature::ReloadHeldItemModel.

#include "SEffectsHolder.h"  // verified class header (tools/adopt.py)
class AnimBaseWield;

class AnimBaseWield {
public:
    int pad0[4];              // 0x00 - 0x0F
    unsigned char flags;      // 0x10
    void ResetWeaponLods(unsigned char slot);
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    int effects;            // 0x070: SEffectsHolder subobject vptr
    void ReloadHeldItemModel(int slot);
};

// FUNCTION: 0x006A0730
void CCCreature::ReloadHeldItemModel(int slot)
{
    AnimBaseWield* anim = reinterpret_cast<AnimBaseWield*>(reinterpret_cast<SEffectsHolder*>(&effects)->GetAnimation());
    if (anim != 0 && (anim->flags & 2) != 0)
    {
        anim->ResetWeaponLods((unsigned char)slot);
    }
}
