// Supply missing member declarations at the final field without changing the shared layout.
#define unk7B0 unk7B0; void SetCombatTrees(int a); void MarkPlacementDirty(bool applyAtOnce); void Play(int animId, float speed, float blend, unsigned char flag)
#include "SyncAlignLegacy.h"
#undef unk7B0

class GdaTables {
public:
    static int GetAnimState(int animId);
};

class CCObject {
public:
    int unk0;
    int GetPlayingAnimation();
    bool HasAnimation(int id);
    void Play(int id, float speed, float blend, unsigned char flag);
};



// FUNCTION: 0x006AA7E0
void CCCreature::Play(int animId, float speed, float blend, unsigned char flag)
{
    int oldState = GdaTables::GetAnimState(reinterpret_cast<CCObject*>(this)->GetPlayingAnimation());
    int newState = GdaTables::GetAnimState(animId);
    reinterpret_cast<CCObject*>(this)->Play(animId, speed, blend, 1);
    if (flag != 0 || animId == 1)
    {
        reinterpret_cast<SyncAlign*>(pad744)->SetRate(0.0f);
        reinterpret_cast<SyncAlign*>(pad744)->StopPartnerRate();
    }
    if (!reinterpret_cast<CCObject*>(this)->HasAnimation(animId))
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
