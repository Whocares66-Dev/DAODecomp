#include "CreatureProperties.h"
#include <string>
#include <vector>
#include "CreatureProperty.h"
#include "GdaStore.h"
#include <windows.h>
#include "C2DASource.h"
#include "ECBase/ECDynArray.h"

struct GameRules {
    int unk0;
    GdaStore* gdaStore;
};

extern GameRules* g_rules;

class CreatureProperty;

// From src/Game/0x00795BA0_CreatureProperties_RegenerateAll.cpp
// FUNCTION: 0x00795BA0
void CreatureProperties::RegenerateAll(int elapsed)
{
    for (unsigned int i = 0; i < s_defaultProperties.size(); ++i) {
        const ECBase::ECDynArray<CreatureProperty*>& self = *this;
        self[i]->Regenerate(elapsed);
    }
}

// From src/Game/0x00796170_CreatureProperties_CloneDefaultProperties.cpp
// FUNCTION: 0x00796170
void CreatureProperties::CloneDefaultProperties()
{
    ReserveIfAboveSize(s_defaultProperties.size());
    for (unsigned int i = 0; i < s_defaultProperties.size(); ++i) {
        push_back((CreatureProperty*)(*s_defaultProperties.GetOrDefault(i))->Clone(this));
    }
}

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
            CreatureProperty* p = CreatureProperty::Create(reinterpret_cast<ECBase::ECString*>(&label), &name, reinterpret_cast<std::vector<CreatureProperty*>*>(&heroicProperties), this, value);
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
                CreatureProperty* p = CreatureProperty::Create(reinterpret_cast<ECBase::ECString*>(&label), &name, reinterpret_cast<std::vector<CreatureProperty*>*>(&s_partyProperties), 0, value);
                if (p != 0) {
                    p->SetLimitsFromRow(pCVar1, i);
                }
            }
        }
    }
}

// FUNCTION: 0x00796FF0
void CreatureProperties::DeleteHeroicStatList()
{
    heroicProperties.DeleteAllVirtual(false);
}
