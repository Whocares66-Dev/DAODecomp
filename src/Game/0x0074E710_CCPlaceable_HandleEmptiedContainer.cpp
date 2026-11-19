// Candidate for 0x0074E710 CCPlaceable::HandleEmptiedContainer.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    char pad[0x1c];
};
}

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(const wchar_t* s);
};
}

class ItemLocation {
public:
    int GetItemCount();
};

namespace SmartData {
class Attribute {
public:
    void* Get();
    int unk0[4];
};
}

class CCCreature {
public:
    void HandleEmptiedBodyBag(int param);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    virtual void vf00();
    void SetObjectInteractive(unsigned char value);
    void RemoveInteractiveEffect();
};

// keeps its own CCPlaceable: C2229 class 'CCPlaceable' has an illegal zero-sized array
class CCPlaceable : public CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void ForScript_DestroyObject(int param_1);

    char pad0[0x614 - 4];
    int dieWhenEmpty;
    int cannotAddItems;
    char pad1[0x664 - 0x61C];
    unsigned int lootableObjectId;
    char pad2[0x678 - 0x668];
    SmartData::Attribute inventory;

    void GetBodyBagModelName(void* out, void* creature);
    void HandleEmptiedContainer();
};

// FUNCTION: 0x0074E710
void CCPlaceable::HandleEmptiedContainer()
{
    volatile char abStack[4];
    int flag = cannotAddItems;
    if (flag != 0) {
        int count = ((ItemLocation*)inventory.Get())->GetItemCount();
        if (count == 0) {
            SetObjectInteractive(0);
            if (lootableObjectId != 0xffffffff) {
                CCCreature* creature = (CCCreature*)g_clientExoApp->GetCreatureById(lootableObjectId);
                std::wstring name;
                GetBodyBagModelName(&name, creature);
                bool param = ((ECBase::ECString*)&name)->EqualsNoCase(L"plc_bagcoin03_0");
                abStack[0] = param;
                if (creature != 0)
                    creature->HandleEmptiedBodyBag(*(int*)abStack);
                if (param)
                    ForScript_DestroyObject(0);
            }
            if (dieWhenEmpty != 0)
                ForScript_DestroyObject(0);
        }
    }
    int count2 = ((ItemLocation*)inventory.Get())->GetItemCount();
    if (count2 == 0)
        RemoveInteractiveEffect();
}
