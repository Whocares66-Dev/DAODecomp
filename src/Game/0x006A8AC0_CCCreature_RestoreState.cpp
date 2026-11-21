class ItemLocation;

class ItemLocation {
public:
    void MakeAllItemsDroppable(int unused);
};

class Stub {
public:
    __declspec(noinline) ItemLocation** GetAddress_0xC();
    int unk[4];
};

ItemLocation** Stub::GetAddress_0xC() { return (ItemLocation**)&unk[3]; }

namespace SmartData {
template<class T> class Attribute;
template<> class Attribute<unsigned int> {
public:
    int Get();
    int unk[4];
};
}

namespace SmartData {
template<> class Attribute<bool> {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void SetValue(bool value);
    int unk[3];
};
}

class CCParty {
public:
    char pad0[0x1E4];
    int joinGroupId;
    int IsInPartyPool(unsigned int value);
    void SetFollowerState(unsigned int id, int state);
    void OnSelectionChanged();
};

class GroupHostility {
public:
    int ForScript_GetGroupHostility(unsigned int a, unsigned int b);
};

class CClientExoApp {
public:
    char pad0[0x1B0];
    GroupHostility* groupHostility;
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    int GetNextAnimation();
};

class CCCreature {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void UpdateAILevel();
    virtual void RestoreState();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void ForScript_SetGroupId(unsigned int group);

    SmartData::Attribute<unsigned int> attr4;      // 0x004
    char pad1[0x3C0 - 0x14];
    int groupId;                     // 0x3C0
    char pad2[0x4E8 - 0x3C4];
    SmartData::Attribute<bool> isHostile;         // 0x4E8
    char pad3[0x7D4 - 0x4F8];
    unsigned char charType;          // 0x7D4
    char pad4[0xBE0 - 0x7D5];
    Stub equipment;                  // 0xBE0
    Stub inventory;                  // 0xBF0

};

__forceinline void DropAll(Stub* s, int n)
{
    (*s->GetAddress_0xC())->MakeAllItemsDroppable(n);
}

// FUNCTION: 0x006A8AC0
void CCCreature::RestoreState()
{
    if (charType == 1)
    {
        DropAll(&equipment, 1);
        DropAll((Stub*)((char*)*(void**)inventory.GetAddress_0xC() + 8), 1);
        ForScript_SetGroupId(0);
        CCParty* party = g_clientExoApp->GetParty();
        if (party != 0)
        {
            if (party->IsInPartyPool(attr4.Get()) == 0)
            {
                party->SetFollowerState(attr4.Get(), 1);
            }
            party->OnSelectionChanged();
        }
    }
    UpdateAILevel();
    Play(((CCObject*)this)->GetNextAnimation(), 1.0f, -2.0f, 1);
    if (g_clientExoApp != 0 && g_clientExoApp->groupHostility != 0)
    {
        if (g_clientExoApp->GetParty() != 0)
        {
            int gid = groupId;
            int join = g_clientExoApp->GetParty()->joinGroupId;
            int h = g_clientExoApp->groupHostility->ForScript_GetGroupHostility(
                join, gid);
            bool hostile = (h == 1);
            isHostile.SetValue(hostile);
            return;
        }
    }
    isHostile.SetValue(false);
}
