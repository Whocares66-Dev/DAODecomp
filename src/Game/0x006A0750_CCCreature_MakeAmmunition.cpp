// Candidate for 0x006A0750 CCCreature::MakeAmmunition.

namespace std {
class wstring {
public:
    int unk0; wchar_t buffer[8];
    int size;
    int unk18;
    wstring();
    ~wstring();
};
}

#pragma pack(push, 1)
class CResRef {
public:
    int pad0[16]; char unk40;
    CResRef(const std::wstring& s);
};

#pragma pack(pop)
class CItem {
public:
    void SetVariation(unsigned char variation);
};

namespace SmartData {
template<class T> class Attribute {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20();
    virtual void Set(T value);
    int pad4[3];
};
}

class CCItem {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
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
    virtual void vf68(); virtual void vf69(); virtual void vf70(); virtual void vf71();
    virtual void vf72(); virtual void vf73(); virtual void vf74(); virtual void vf75();
    virtual void vf76(); virtual void vf77(); virtual void vf78(); virtual void vf79();
    virtual void vf80(); virtual void vf81(); virtual void vf82(); virtual void vf83();
    virtual void vf84(); virtual void vf85(); virtual void vf86(); virtual void vf87();
    virtual void vf88(); virtual void vf89(); virtual void vf90(); virtual void vf91();
    virtual void vf92(); virtual void vf93(); virtual void vf94(); virtual void vf95();
    virtual void vf96(); virtual void vf97(); virtual void vf98(); virtual void vf99();
    virtual void vf100(); virtual void vf101(); virtual void vf102(); virtual void vf103();
    virtual void vf104(); virtual void vf105(); virtual void vf106(); virtual void vf107();
    virtual void vf108(); virtual void vf109(); virtual void vf110(); virtual void vf111();
    virtual void LoadTemplate(void* resref, bool flag, void* tag);

    CCItem(int id, int baseItem);
    unsigned short GetBaseItem() { return baseItem; }
    unsigned char GetAppearance() { return appearance; }

    char pad0[0x440 - 4];
    CItem itemBase;               // 0x440
    char pad1[0x464 - 0x441];
    unsigned short baseItem;      // 0x464
    unsigned char appearance;     // 0x466
    char pad2[0x4B0 - 0x467];
    unsigned char droppable;      // 0x4B0
    char pad3[0x5D0 - 0x4B1];
    SmartData::Attribute<bool> defaultAmmo;           // 0x5D0
    char pad4[0x700 - 0x5E0];
};

class C2DASource {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9();
    virtual void GetIntByRowId(unsigned int row, unsigned int col, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;           // 0x4
    void GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c);
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int* out);
};

extern CRules* g_rules;
extern unsigned int g_inventoryFlags;

class CCCreature {
public:
    void MakeAmmunition(int ammoBaseItem, CCItem* launcher, int weaponSet);
    void Equip(CCItem* item, int slot, int set);
};

// FUNCTION: 0x006A0750
void CCCreature::MakeAmmunition(int ammoBaseItem, CCItem* launcher, int weaponSet)
{
    if ((g_inventoryFlags & 0x200) == 0)
    {
        CCItem* item = new CCItem(-1, (int)ammoBaseItem);
        item->defaultAmmo.Set(true);
        item->droppable = 0;
        std::wstring str;
        g_rules->GetString(6, item->GetBaseItem(), 0x575cb751, &str);
        if (str.size != 0)
        {
            __declspec(align(1)) CResRef resref(str);
            item->LoadTemplate(&resref, false, 0);
        }
        int tableId;
        g_rules->GetInt(6, launcher->GetBaseItem(), 0x43b54707, &tableId);
        GdaStore* store = g_rules->gdaStore;
        C2DASource* table = store->FindTable(tableId);
        if (table != 0)
        {
            int variation = 1;
            table->GetIntByRowId(launcher->GetAppearance(), 0xefce6d44, &variation);
            item->itemBase.SetVariation((unsigned char)variation);
        }
        Equip(item, 2, weaponSet);
    }
}
