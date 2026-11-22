#include <windows.h>
#include "C2DASource.h"
// Add the engine default-constructor declaration omitted by this header.
// This only adds a member function; the verified string layout is unchanged.
#define capacity capacity; wstring()
#include "CreatureProperty.h"
#undef capacity

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct GameRules {
    int unk0;
    GdaStore* gdaStore;
};
extern GameRules* g_rules;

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
        int n = reinterpret_cast<int (__thiscall*)(C2DASource*)>((*reinterpret_cast<void***>(pCVar1))[5])(pCVar1);
        heroicProperties.ReserveIfAboveSize(n);
        for (int i = 0; i < n; ++i) {
            std::wstring name;
            pCVar1->GetStringByRowIndex(i, 0x1f872a59, &name);
            std::wstring label;
            pCVar1->GetStringByRowIndex(i, 0x12a02374, &label);
            int value;
            pCVar1->GetIntByRowIndex(i, 0x106ccdd5, &value);
            CreatureProperty* p = CreatureProperty::Create(reinterpret_cast<String*>(&label), &name, reinterpret_cast<std::vector<CreatureProperty*>*>(&heroicProperties), this, value);
            if (p != 0) {
                p->SetLimitsFromRow(pCVar1, i);
            }
        }
    }
    if (isHero == true) {
        pCVar1 = g_rules->gdaStore->FindTable(0x10e);
        if (pCVar1 != 0) {
            int n = reinterpret_cast<int (__thiscall*)(C2DASource*)>((*reinterpret_cast<void***>(pCVar1))[5])(pCVar1);
            s_partyProperties.ReserveIfAboveSize(n);
            for (int i = 0; i < n; ++i) {
                std::wstring name;
                pCVar1->GetStringByRowIndex(i, 0x1f872a59, &name);
                std::wstring label;
                pCVar1->GetStringByRowIndex(i, 0x12a02374, &label);
                int value;
                pCVar1->GetIntByRowIndex(i, 0x106ccdd5, &value);
                CreatureProperty* p = CreatureProperty::Create(reinterpret_cast<String*>(&label), &name, reinterpret_cast<std::vector<CreatureProperty*>*>(&s_partyProperties), 0, value);
                if (p != 0) {
                    p->SetLimitsFromRow(pCVar1, i);
                }
            }
        }
    }
}
