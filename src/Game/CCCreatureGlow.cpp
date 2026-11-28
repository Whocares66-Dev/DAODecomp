#include "CCCreature.h"
#include "AnimBase.h"
#include "Math/Vector3.h"

// Not in CCCreature.cpp: SetGlow calls the out-of-line Vector3::Zero copy
// 0x004D4F10, CreateCoarseSelectionActor there the copy 0x00465770: the two
// came from different object files, and one unit emits only one copy.
// FUNCTION: 0x006A1B80
void CCCreature::SetGlow(int param_1)
{
    static float s_glowColorHostile[3] = {130.0f / 255.0f, 40.0f / 255.0f, 40.0f / 255.0f};
    static float s_glowColorFriendly[3] = {120.0f / 255.0f, 100.0f / 255.0f, 50.0f / 255.0f};
    AnimBase *anim = GetAnimation();
    if (anim != 0)
    {
        switch (param_1)
        {
        case 0:
            anim->SetTintColor(&Vector3::Zero(), false);
            return;
        case 1:
            if (isHostile.Get())
                anim->SetTintColor((const Vector3 *)s_glowColorHostile, false);
            else
                anim->SetTintColor((const Vector3 *)s_glowColorFriendly, false);
            return;
        }
    }
}
