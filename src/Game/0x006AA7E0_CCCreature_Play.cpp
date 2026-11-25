// Supply missing member declarations at the final field without changing the shared layout.
#include "CCCreature.h"

class GdaTables {
public:
    static int GetAnimState(int animId);
};




// FUNCTION: 0x006AA7E0
void CCCreature::Play(int animId, float speed, float blend, unsigned char flag)
{
    int oldState = GdaTables::GetAnimState(CCObject::GetPlayingAnimation());
    int newState = GdaTables::GetAnimState(animId);
    CCObject::Play(animId, speed, blend, 1);
    if (flag != 0 || animId == 1)
    {
        syncAlign.SetRate(0.0f);
        syncAlign.StopPartnerRate();
    }
    if (!CCObject::HasAnimation(animId))
    {
        return;
    }
    if (animId == 100 || animId == 110)
    {
        SetCombatTrees(1);
    }
    else if (animId == 101 || animId == 111)
    {
        SetCombatTrees(0);
    }
    if (newState == 1 || newState != oldState)
    {
        MarkPlacementDirty(false);
    }
}
