// Candidate for 0x006BD4D0 CCCreature::AIUpdate.

namespace SmartData {
template<class T> class Attribute {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void Set(T v);
    T Get();
    unsigned char GetByte_0xC();
    T value;
    char pad[0x0C - sizeof(T)];
};
}

class CCCombatData {
public:
    int unk0;
    unsigned int attackTargetId;
};

class CCCreatureStats {
public:
    void TickCooldowns(float dt);
    void UpdateQuickbarUsable();
    void RebuildQuickbar();
    void RefreshCreatureAttributes();
};

static const volatile float roomVisibilityThreshold = 0.7f;
class CRoom {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26();
    virtual float vf6C();
};

class CClientExoApp;
extern CClientExoApp* g_clientExoApp;

class CCParty {
public:
    int IsInParty(unsigned int id);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
};

class CCObject {
public:
    virtual ~CCObject();
    void DispatchAnimationEvents(bool soundOnly);
    bool ApplyFade(bool force);
};

class CCCreature : public CCObject {
public:
    virtual ~CCCreature();
    virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43();
    virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47();
    virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51();
    virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55();
    virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63();
    virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67();
    virtual void UpdateMovement(float dt);
    virtual void vf69(); virtual void vf70(); virtual void vf71(); virtual void vf72();
    virtual void vf73(); virtual void vf74(); virtual void vf75(); virtual void vf76();
    virtual void SetShownInRoom(bool on);
    virtual void vf78(); virtual void vf79(); virtual void vf80(); virtual void vf81();
    virtual void vf82(); virtual void vf83(); virtual void vf84(); virtual void vf85();
    virtual void vf86(); virtual void vf87();
    virtual void AIUpdate(float arg);
    virtual void vf89(); virtual void vf90(); virtual void vf91(); virtual void vf92();
    virtual void vf93(); virtual void vf94(); virtual void vf95(); virtual void vf96();
    virtual void vf97(); virtual void vf98(); virtual void vf99(); virtual void vf100();
    virtual void vf101(); virtual void vf102(); virtual void vf103(); virtual void vf104();
    virtual void vf105(); virtual void vf106(); virtual void vf107(); virtual void vf108();
    virtual void vf109(); virtual void vf110(); virtual void vf111(); virtual void vf112();
    virtual void vf113(); virtual void vf114(); virtual void vf115();
    virtual int IsDead();

    bool ThrottleUpdate(float* p);
    void UpdateMovementSoundState(float dt);
    void UpdateBodyTilt(float dt);
    void UpdateLookAt(float dt);
    void UpdateCorpseDecay(int dtMs);
    void UpdateMeleeRingCentre(int ringIndex);
    void UpdateSelectionRing(bool on);
    void RefreshPoolMemberState();
    void RefreshHandItemStealth();
    void UpdateControllerExtents();

    SmartData::Attribute<unsigned int> attr4;   // 0x004
    char pad1[0x23D - 0x14];
    bool notHeldByCutscene;                     // 0x23D
    char pad2[0x41C - 0x23E];
    CRoom* room;                                // 0x41C
    char pad3[0x4F8 - 0x420];
    SmartData::Attribute<bool> isInParty;       // 0x4F8
    SmartData::Attribute<bool> isDeadAttribute; // 0x508
    SmartData::Attribute<int> combatTarget;     // 0x518
    char pad4[0x7C4 - 0x528];
    SmartData::Attribute<CCCreatureStats*> stats; // 0x7C4
    char pad5[0xB48 - 0x7D4];
    int meleeRingFirst;                         // 0xB48
    int meleeRingLast;                          // 0xB4C
    char pad6[0xBD4 - 0xB50];
    int combatantType;                          // 0xBD4
    char pad7[0xC60 - 0xBD8];
    CCCombatData* combatData;                   // 0xC60
};

// FUNCTION: 0x006BD4D0
void CCCreature::AIUpdate(float arg)
{
    if (!ThrottleUpdate(&arg))
    {
        DispatchAnimationEvents(false);
        return;
    }
    if (combatantType == 0)
    {
        unsigned int id = attr4.Get();
        isInParty.Set(g_clientExoApp->GetParty()->IsInParty(id) == 1);
    }
    UpdateMovementSoundState(arg);
    DispatchAnimationEvents(false);
    UpdateMovement(arg);
    UpdateBodyTilt(arg);
    UpdateLookAt(arg);
    UpdateCorpseDecay((int)(arg * 1000.0));
    if (notHeldByCutscene)
    {
        SetShownInRoom(room != 0 && (*(CRoom* volatile*)&room)->vf6C() < roomVisibilityThreshold);
    }
    int count;
    if (meleeRingFirst == 0)
        count = 0;
    else
        count = (meleeRingLast - meleeRingFirst) >> 2;
    for (unsigned int i = 0; i < (unsigned int)count; ++i)
    {
        UpdateMeleeRingCentre(i);
    }
    if (combatantType == 0)
    {
        int cur = isDeadAttribute.GetByte_0xC();
        if (cur != (IsDead() == 1))
        {
            isDeadAttribute.Set(IsDead() == 1);
        }
        unsigned int targetId = combatData->attackTargetId;
        combatTarget.Set(g_clientExoApp->GetCreatureById(targetId));
        if (stats.Get() != 0)
        {
            stats.Get()->TickCooldowns(arg);
        }
        stats.Get()->UpdateQuickbarUsable();
        stats.Get()->RebuildQuickbar();
        UpdateSelectionRing(false);
        stats.Get()->RefreshCreatureAttributes();
        RefreshPoolMemberState();
        RefreshHandItemStealth();
    }
    ApplyFade(false);
    UpdateControllerExtents();
}





