// Candidate for 0x006A91E0 CCCreature::ForScript_SpawnBodyBag.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

class CResRef {
public:
    char pad[0x44];
    void* FromWString(void* wstring);
};

namespace SmartData {
class Attribute {
public:
    int pad[4];
    unsigned int Get();
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class CCArea {
public:
    void* CreateObject(int type, CResRef* templateRef, float* position);
};

class CClientExoApp {
public:
    class CCPlaceable* GetPlaceableById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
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
    virtual int GetArea();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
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
    virtual void ForScript_SetLocName(void* name);
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void ForScript_SetPlot(unsigned char p);
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();

    SmartData::Attribute attr4;   // 0x04
    char pad0[0xD4 - 0x14];
    Stub nameStub;                // 0xD4
    char pad1[0x120 - 0xD5];
    float position[4];            // 0x120
    float orientation[4];         // 0x130

    void AddInteractiveEffect();
    void SetPosition(float* pos, bool force);
    void SetOrientation(float* v);
    void UpdateRoom();
    void SetObjectInteractive(unsigned char value);
};

// keeps its own CCPlaceable: C2229 class 'CCPlaceable' has an illegal zero-sized array
class CCPlaceable : public CCObject {
public:
    char pad2[0x664 - 0x140];
    unsigned int lootableObjectId;  // 0x664
    void SetIsBodyBag(int flag);
};

class CCCreature : public CCObject {
public:
    virtual int IsDead();
    char pad3[0x790 - 0x140];
    unsigned int bodyBagId;         // 0x790
    char pad4[0xB60 - 0x794];
    void* creaturePoolRef;          // 0xB60

    int GetDecayBehaviour();
    void SetDecayDelay(int delay);
    bool HasLootableItems();
    void ForScript_SpawnBodyBag(bool flag);
};

// FUNCTION: 0x006A91E0
void CCCreature::ForScript_SpawnBodyBag(bool flag)
{
    static const char* s_bodyBagTemplateResRef;
    unsigned int none = 0xffffffff;
    if (GetDecayBehaviour() == 3)
    {
        SetDecayDelay(1000);
    }
    if (!flag)
    {
        if (IsDead() == 0)
        {
            return;
        }
        if (!HasLootableItems() && bodyBagId == none)
        {
            return;
        }
        if (creaturePoolRef != 0)
        {
            return;
        }
    }
    CCArea* area = (CCArea*)GetArea();
    if (area != 0)
    {
        CResRef resref;
        {
            std::wstring name(s_bodyBagTemplateResRef);
            resref.FromWString(&name);
        }
        CCPlaceable* obj;
        if (bodyBagId == none)
        {
            obj = (CCPlaceable*)area->CreateObject(10, &resref, position);
        }
        else
        {
            obj = g_clientExoApp->GetPlaceableById(bodyBagId);
        }
        if (obj != 0)
        {
            AddInteractiveEffect();
            bodyBagId = obj->attr4.Get();
            obj->lootableObjectId = attr4.Get();
            obj->SetPosition(position, false);
            obj->SetOrientation(orientation);
            obj->UpdateRoom();
            obj->SetIsBodyBag(1);
            obj->ForScript_SetPlot(1);
            obj->SetObjectInteractive(1);
            obj->ForScript_SetLocName(nameStub.GetAddress_0xC());
        }
    }
}
