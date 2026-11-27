#include "CreatureAbilities.h"
#include "AbilityInstance.h"
#include "SmartData/Attribute.h"
#include "ECBase/ECString.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCModule.h"
#include "C2DASource.h"
#include "CRules.h"
#include "GdaStore.h"
#include "Gff4/BlockRef.h"
#include "QuickslotEntry.h"
#include "Ability.h"

using ECBase::ECString;

extern ECString g_emptyString;

extern CRules* g_rules;
extern const wchar_t DAT_00ADEE0C[];
extern unsigned int g_quickbarFieldIds[5];

typedef Map<int, QuickslotEntry*> QuickbarMap;

static __forceinline C2DASource* FindTableByName(GdaStore* store, const ECString& name)
{
    return store->FindTableByName(const_cast<ECString*>(&name));
}

static __forceinline void SaveQuickbarString(Gff4::BlockRef& block, unsigned int field, const ECString& value)
{
    block.SetStringById(field, const_cast<ECString*>(&value));
}

static __forceinline const wchar_t& characterOrTerminator(const ECString& text, ECString::size_type index)
{
    if (index <= text.size())
        return text[index];
    return text[text.size()];
}

unsigned int GetAbilityType(int abilityId, int flag);

// FUNCTION: 0x00629F90
SmartData::Attribute<ECBase::ECDynArray<AbilityInstance*> >* CreatureAbilities::GetInstanceList(unsigned int abilityType)
{
    switch (abilityType) {
    case 3:
        return &this->skills;
    case 2:
        return &this->spells;
    case 4:
        return &this->itemAbilities;
    case 1:
        return &this->talents;
    default:
        return &this->talents;
    }
}

// From src/Game/0x0062A3B0_CreatureAbilities_GetModuleListWithCurrent.cpp
// FUNCTION: 0x0062A3B0
ECString CreatureAbilities::GetModuleListWithCurrent()
{
    ECString name = g_clientExoApp->GetModule()->ForScript_GetName();
    if (moduleList.find(name, 0) == ECString::npos) {
        if (moduleList != &g_emptyString && characterOrTerminator(moduleList, moduleList.size() - 1) != L';') {
            moduleList = moduleList + ";";
        }
        return moduleList + name + L";";
    }
    return moduleList;
}

// FUNCTION: 0x0062A560
ECString CreatureAbilities::GetModuleOverrideListWithCurrent()
{
    C2DASource* table = FindTableByName(g_rules->gdaStore, L"ModuleOverrides");
    ECString name = g_clientExoApp->GetModule()->ForScript_GetName();
    ECString sp;
    if (name.EqualsNoCase("single player")) {
        sp.Assign(L"SP");
    }
    if (table != 0) {
        ECString value;
        int count = table->vf14();
        for (int i = 0; i < count; ++i) {
            table->GetStringByRowIndex(i, 0xc9112dda, &value);
            if (value.Trim(DAT_00ADEE0C).EqualsNoCase(name)) {
                table->GetStringByRowIndex(i, 0x634d845d, &sp);
            }
        }
    }
    if (sp != &g_emptyString) {
        if (moduleOverrideList != &g_emptyString) {
            if (characterOrTerminator(moduleOverrideList, moduleOverrideList.size() - 1) != L';') {
                moduleOverrideList.append(";");
            }
        }
        return moduleOverrideList + sp + ";";
    }
    return moduleOverrideList;
}

// FUNCTION: 0x0062A980
void CreatureAbilities::RemoveInstancesFromStats(unsigned int abilityType, void* creature)
{
    ECBase::ECDynArray<AbilityInstance*>* instances = GetInstanceList(abilityType)->GetValueAddress();
    unsigned int count = instances->size();
    for (unsigned int i = 0; i < count; ++i) {
        AbilityInstance* instance = (*instances)[i];
        if (instance != 0) {
            Ability* ability = instance->abilityTemplate.Get();
            if (ability != 0) {
                static_cast<CCCreature*>(creature)->stats.Get()->RemoveAbility(ability->abilityId.Get(), abilityType, 0, 3);
            }
        }
    }
}

// FUNCTION: 0x0062AA20
bool CreatureAbilities::HasItemAbilitySource(int abilityId, void* itemTag, int itemId)
{
    AbilityInstance* ai = reinterpret_cast<AbilityInstance*>(this)->FindInList(abilityId, GetInstanceList(4)->GetValueAddress(), static_cast<ECString*>(itemTag));
    if (ai != 0) {
        SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup>* source = &ai->sourceItem;
        if (source->Get() != 0xffffffff) {
            int want = itemId;
            if (want == -1 || source->Get() == static_cast<unsigned int>(want)) {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x0062AA80
bool CreatureAbilities::CanUseItem(int abilityId, CCCreature* creature, ECString* tag)
{
    bool result = false;
    if (creature != 0) {
        AbilityInstance* ai = reinterpret_cast<AbilityInstance*>(this)->FindInList(abilityId, GetInstanceList(4)->GetValueAddress(), tag);
        if (ai != 0) {
            unsigned int id = ai->sourceItem.Get();
            CCItem* item = g_clientExoApp->GetItemById(id);
            if (item != 0) {
                result = creature->ForScript_CanUseItem(item);
            }
        }
    }
    return result;
}

// FUNCTION: 0x0062ACA0
bool CreatureAbilities::HasQuickslotFor(int abilityId, ECBase::ECString* itemTag)
{
    QuickbarMap& bar = quickbars[activeQuickbar];
    QuickbarMap::Iterator cursor((QuickbarMap::Iterator::UninitTag()));
    if (!bar.entries.empty()) {
        cursor.it = bar.entries.begin();
        cursor.valid = true;
        do {
            QuickslotEntry* entry = bar.Value(cursor);
            if (entry && entry->unk0 == abilityId &&
                (!itemTag || !itemTag->size() || *itemTag == entry->name))
                return true;
            if (!cursor.valid) break;
            ++cursor.it;
            if (cursor.it == bar.entries.end()) break;
        } while (cursor.valid);
    }
    return false;
}

// FUNCTION: 0x0062AD80
int CreatureAbilities::NextFreeQuickslot(int from)
{
    QuickbarMap& bar = quickbars[activeQuickbar];
    QuickbarMap::Iterator cursor((QuickbarMap::Iterator::UninitTag()));
    if (bar.entries.empty()) {
        cursor.valid = false;
    } else {
        cursor.it = bar.entries.begin();
        cursor.valid = true;
        if (bar.Key(cursor) > from) return from;
    }
    int last = 0;
    while (cursor.valid) {
        last = bar.Key(cursor);
        QuickbarMap::Iterator previous((QuickbarMap::Iterator::UninitTag()));
        previous.it = cursor.it;
        previous.valid = cursor.valid;
        ++cursor.it;
        if (cursor.it == bar.entries.end() || !cursor.valid) break;
        if (bar.Key(cursor) - bar.Key(previous) > 1 && from < bar.Key(cursor)) {
            if (bar.Key(previous) + 1 > from) return bar.Key(previous) + 1;
            return from;
        }
    }
    if (last + 1 > from) return last + 1;
    return from;
}

// FUNCTION: 0x0062AF50
void CreatureAbilities::DetachInstanceCooldown(int abilityId, int type, ECString* tag)
{
    AbilityInstance* ai = reinterpret_cast<AbilityInstance*>(this)->FindInList(abilityId, GetInstanceList(type)->GetValueAddress(), tag);
    if (ai != 0) {
        ai->SetCooldownEntry(0);
    }
}

// FUNCTION: 0x0062AF90
AbilityInstance* CreatureAbilities::FindInstance(int abilityId, void* itemTag)
{
    unsigned int abilityType = GetAbilityType(abilityId, 0);
    if (abilityType == 0) {
        return 0;
    }
    return reinterpret_cast<AbilityInstance*>(this)->FindInList(abilityId, GetInstanceList(abilityType)->GetValueAddress(), static_cast<ECString*>(itemTag));
}

// From src/Game/0x0062AFD0_CreatureAbilities_SetInstanceError.cpp
// FUNCTION: 0x0062AFD0
void CreatureAbilities::SetInstanceError(int abilityId, int errorStrRef, ECString* itemTag)
{
    AbilityInstance* inst = FindInstance(abilityId, itemTag);
    if (inst != 0) {
        inst->isError.Set(errorStrRef != -1);
        inst->error.Set(errorStrRef);
    }
}

// FUNCTION: 0x0062B1E0
void CreatureAbilities::SaveQuickbars(Gff4::BlockRef* saveStruct)
{
    char setting;
    for (unsigned int barIndex = 0; barIndex < 5; ++barIndex) {
        QuickbarMap& bar = quickbars[barIndex];
        Gff4::BlockRef list;
        saveStruct->GetStructListField(&list, g_quickbarFieldIds[barIndex]);
        if (list.block) {
            list.ResizeList(bar.entries.size());
            unsigned int index = 0;
            QuickbarMap::Iterator cursor((QuickbarMap::Iterator::UninitTag()));
            if (bar.entries.empty()) {
                cursor.valid = false;
            } else {
                cursor.it = bar.entries.begin();
                cursor.valid = true;
            }
            while (cursor.valid) {
                QuickslotEntry* entry = bar.Value(cursor);
                if (entry) {
                    Gff4::BlockRef item;
                    list.GetStructListElement(&item, index);
                    item.SetUInt32(0x3fb7, &entry->unk0);
                    SaveQuickbarString(item, 0x3fb8, entry->name);
                    if (item.HasField(0x3fbf)) {
                        SaveQuickbarString(item, 0x3fbf, ECString(static_cast<ResRef*>(entry->resRef)->ToCString()));
                    }
                    if (item.HasField(0x3fcb)) {
                        setting = static_cast<char>(bar.Key(cursor));
                        item.SetInt8(0x3fcb, &setting);
                    }
                }
                bar.Next(cursor);
                ++index;
            }
        }
    }
    if (saveStruct->HasField(0x3fbd)) {
        int active = activeQuickbar;
        saveStruct->SetUInt32(0x3fbd, &active);
    }
    if (saveStruct->HasField(0x3fbe)) {
        setting = quickbarLocked.Get();
        saveStruct->SetInt8(0x3fbe, &setting);
    }
    if (saveStruct->HasField(0x3fc9)) {
        setting = static_cast<char>(autoLevelUp.Get());
        saveStruct->SetInt8(0x3fc9, &setting);
    }
    if (saveStruct->HasField(0x3fd3)) SaveQuickbarString(*saveStruct, 0x3fd3, GetModuleListWithCurrent());
    if (saveStruct->HasField(0x3fd4)) SaveQuickbarString(*saveStruct, 0x3fd4, GetModuleOverrideListWithCurrent());
}
