#include <windows.h>

namespace std {
struct wstring {
    wchar_t buf[8];
    wchar_t* ptr;
    unsigned int size;
    unsigned int capacity;
    wstring();
    ~wstring();
};
}

class C2DASource;

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct GameRules {
    int unk0;
    GdaStore* gdaStore;
};
extern GameRules* g_rules;

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual int GetRowCount();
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
    virtual void GetStringByRowIndex(unsigned int row, unsigned int key, std::wstring* out);
    virtual void vf44();
    virtual void GetIntByRowIndex(unsigned int row, unsigned int key, int* out);
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void ReserveIfAboveSize(unsigned int n);
    void DeleteAllVirtual(bool freeStorage);
    int unk0;
    int unk4;
    int unk8;
    int unkC;
};
}

class CreatureProperty;

class CreatureProperty {
public:
    static CreatureProperty* Create(std::wstring* a, std::wstring* b, ECBase::ECDynArray<CreatureProperty*>* list, void* owner, int engineLink);
    void SetLimitsFromRow(void* table, unsigned int row);
};

class CreatureProperties {
public:
    void LoadHeroicDefinitions(bool isHero);
    char pad0[0x10];
    ECBase::ECDynArray<CreatureProperty*> heroicProperties;
    static ECBase::ECDynArray<CreatureProperty*> s_partyProperties;
};

// FUNCTION: 0x007966D0
void CreatureProperties::LoadHeroicDefinitions(bool isHero)
{
    C2DASource* pCVar1 = g_rules->gdaStore->FindTable(0x10d);
    if (pCVar1 != 0) {
        int n = pCVar1->GetRowCount();
        heroicProperties.ReserveIfAboveSize(n);
        for (int i = 0; i < n; ++i) {
            std::wstring name;
            pCVar1->GetStringByRowIndex(i, 0x1f872a59, &name);
            std::wstring label;
            pCVar1->GetStringByRowIndex(i, 0x12a02374, &label);
            int value;
            pCVar1->GetIntByRowIndex(i, 0x106ccdd5, &value);
            CreatureProperty* p = CreatureProperty::Create(&label, &name, &heroicProperties, this, value);
            if (p != 0) {
                p->SetLimitsFromRow(pCVar1, i);
            }
        }
    }
    if (isHero == true) {
        pCVar1 = g_rules->gdaStore->FindTable(0x10e);
        if (pCVar1 != 0) {
            int n = pCVar1->GetRowCount();
            s_partyProperties.ReserveIfAboveSize(n);
            for (int i = 0; i < n; ++i) {
                std::wstring name;
                pCVar1->GetStringByRowIndex(i, 0x1f872a59, &name);
                std::wstring label;
                pCVar1->GetStringByRowIndex(i, 0x12a02374, &label);
                int value;
                pCVar1->GetIntByRowIndex(i, 0x106ccdd5, &value);
                CreatureProperty* p = CreatureProperty::Create(&label, &name, &s_partyProperties, 0, value);
                if (p != 0) {
                    p->SetLimitsFromRow(pCVar1, i);
                }
            }
        }
    }
}
