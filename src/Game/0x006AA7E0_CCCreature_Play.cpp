class GdaTables {
public:
    static int GetAnimState(int animId);
};

class SyncAlign {
public:
    int pad0[4];
    void SetRate(float rate);
    void StopPartnerRate();
};

class CCObject {
public:
    int unk0;
    int GetPlayingAnimation();
    bool HasAnimation(int id);
    void Play(int id, float speed, float blend, unsigned char flag);
};

class CCCreature : public CCObject {
public:
    char pad0[0x744 - 4];
    SyncAlign syncAlign;      // 0x744
    void SetCombatTrees(int a);
    void MarkPlacementDirty(bool applyAtOnce);
    void Play(int animId, float speed, float blend, unsigned char flag);
};

// FUNCTION: 0x006AA7E0
void CCCreature::Play(int animId, float speed, float blend, unsigned char flag)
{
    int oldState = GdaTables::GetAnimState(GetPlayingAnimation());
    int newState = GdaTables::GetAnimState(animId);
    CCObject::Play(animId, speed, blend, 1);
    if (flag != 0 || animId == 1)
    {
        syncAlign.SetRate(0.0f);
        syncAlign.StopPartnerRate();
    }
    if (!HasAnimation(animId))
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
