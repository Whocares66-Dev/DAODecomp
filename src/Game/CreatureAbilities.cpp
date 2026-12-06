#include "PCH/GamePCH.h"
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
#include "Gff4/Block.h"
#include "Gff4/Field.h"
#include "Gff4/File.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include "ItemTemplate.h"
#include "QuickslotEntry.h"
#include "Ability.h"
#include "GuiAbilityRecords.h"
#include "CCItem.h"
#include "AbilityChains.h"
#include "EclipseGame.h"
#include "Destroyer/DestroyerHelper.h"
#include "CooldownEntry.h"

using ECBase::ECString;

extern ECString g_emptyString;

extern CRules *g_rules;

extern const unsigned int g_quickbarFieldIds[5] = {16308, 16313, 16314, 16315, 16316};

typedef Map<int, QuickslotEntry *> QuickbarMap;

typedef ECBase::ECDynArray<AbilityInstance *> AbilityInstanceList;

namespace Destroyer
{
void __fastcall AddAbilityInstance(std::list<DestroyerHelperBase *> *helpers, void *, AbilityInstance *instance);

}

static __forceinline C2DASource *FindTableByName(GdaStore *store, const ECString &name)
{
    return store->FindTableByName(const_cast<ECString *>(&name));
}

static __forceinline void SaveQuickbarString(Gff4::BlockRef &block, unsigned int field, const ECString &value)
{
    block.SetStringById(field, const_cast<ECString *>(&value));
}

static __forceinline const wchar_t &characterOrTerminator(const ECString &text, ECString::size_type index)
{
    if (index <= text.size())
        return text[index];
    return text[text.size()];
}

int GetAbilityType(unsigned int abilityId, int flag);

#include "AbilityGUIInfo.h"
#include "AbilityTreeNode.h"
#include "Core/ListQueue.h"
#include "DeletingMap.h"
#include "ResRef.h"

int __cdecl GetAbilityType(unsigned int ability, int hint);

DeletingMap<unsigned int, Ability *> g_guiAbilityRecords;

typedef DeletingMap<unsigned int, Ability *>::Tree::_Mybase AbilityMapTree;

static __declspec(noinline) void __fastcall EraseQuickslot(QuickbarMap *bar, void *, const int &key)
{
    QuickbarMap::Tree::iterator it;
    it = bar->entries.find(key);
    if (it != bar->entries.end())
    {
        delete it->second;
        bar->entries.erase(it);
    }
}

template __declspec(noinline) void AbilityMapTree::_Erase(_Nodeptr);

AbilityTreeNode AbilityChains::s_skillRoot;

AbilityTreeNode AbilityChains::s_spellRoot;

AbilityTreeNode AbilityChains::s_talentRoot;

template <> inline __declspec(noinline) void std::vector<AbilityChains *>::push_back(AbilityChains *const &value)
{
    if (size() < capacity())
    {
        _Mylast = _Ufill(_Mylast, 1, value);
    }
    else
    {
        insert(end(), value);
    }
}

template __declspec(noinline) std::pair<std::list<Ability *>::iterator, bool>::pair();

// FUNCTION: 0x004E7DE0 ECBase::ECDynArray<QueuedAbility>::operator=

// FUNCTION: 0x0060C0C0 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberId

// FUNCTION: 0x00629F90
SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup> *CreatureAbilities::
    GetInstanceList(unsigned int abilityType)
{
    switch (abilityType)
    {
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

// FUNCTION: 0x00629FD0
QuickslotEntry::QuickslotEntry() : abilityId(0)
{
    resRef.FromCString("");
    errorReason = -1;
    flag68 = true;
}

static __forceinline std::vector<AbilityInstance *>::size_type AbilityInstanceVectorSize(
    const ECBase::ECDynArray<AbilityInstance *> *v)
{
    __pragma(inline_depth(0)) std::vector<AbilityInstance *>::size_type n = v->size();
    __pragma(inline_depth(255)) return n;
}

template __declspec(noinline) void std::list<Destroyer::DestroyerHelperBase *>::push_back(
    Destroyer::DestroyerHelperBase *const &);

namespace Destroyer
{
// FUNCTION: 0x0062A100
template <class T> void DestroyerHelper<T>::Destroy()
{
    delete instance;
}
} // namespace Destroyer

template class Destroyer::DestroyerHelper<AbilityInstance>;

// FUNCTION: 0x0062A1B0
void AbilityInstance::ReadItemDisplay(AbilityInstance *instance, ResRef *itemTemplate)
{
    int abilityId;
    ECBase::ECString description;
    ItemTemplate::ReadDisplay(*reinterpret_cast<const CResRef *>(itemTemplate),
                              instance->sourceItemName.GetValueAddress(), instance->itemIcon.GetValueAddress(),
                              &description, &abilityId);
}

// FUNCTION: 0x0062A300
AbilityInstance *AbilityInstance::FindInList(int abilityId, ECBase::ECDynArray<AbilityInstance *> *instanceList,
                                             ECBase::ECString *itemTag)
{
    unsigned int i = 0;
    if (AbilityInstanceVectorSize(instanceList) > 0)
    {
        do
        {
            AbilityInstance *instance = (*instanceList)[i];
            if (instance != 0 && instance->abilityTemplate.Get() != 0 &&
                instance->abilityTemplate.Get()->abilityId.Get() == abilityId &&
                (itemTag == 0 || itemTag->size() == 0 ||
                 itemTag->EqualsNoCase(*instance->sourceItemTag.GetValueAddress())))
            {
                return instance;
            }
            ++i;
        } while (i < AbilityInstanceVectorSize(instanceList));
    }
    return 0;
}

// From src/Game/0x0062A3B0_CreatureAbilities_GetModuleListWithCurrent.cpp
// FUNCTION: 0x0062A3B0
ECString CreatureAbilities::GetModuleListWithCurrent()
{
    ECString name = g_clientExoApp->GetModule()->ForScript_GetName();
    if (moduleList.find(name, 0) == ECString::npos)
    {
        if (moduleList != &g_emptyString && characterOrTerminator(moduleList, moduleList.size() - 1) != L';')
        {
            moduleList = moduleList + ";";
        }
        return moduleList + name + L";";
    }
    return moduleList;
}

// FUNCTION: 0x0062A560
ECString CreatureAbilities::GetModuleOverrideListWithCurrent()
{
    C2DASource *table = FindTableByName(g_rules->gdaStore, L"ModuleOverrides");
    ECString name = g_clientExoApp->GetModule()->ForScript_GetName();
    ECString sp;
    if (name.EqualsNoCase("single player"))
    {
        sp.Assign(L"SP");
    }
    if (table != 0)
    {
        ECString value;
        int count = table->vf14();
        for (int i = 0; i < count; ++i)
        {
            table->GetStringByRowIndex(i, 0xc9112dda, &value);
            if (value.Trim(L" \t").EqualsNoCase(name))
            {
                table->GetStringByRowIndex(i, 0x634d845d, &sp);
            }
        }
    }
    if (sp != &g_emptyString)
    {
        if (moduleOverrideList != &g_emptyString)
        {
            if (characterOrTerminator(moduleOverrideList, moduleOverrideList.size() - 1) != L';')
            {
                moduleOverrideList.append(";");
            }
        }
        return moduleOverrideList + sp + ";";
    }
    return moduleOverrideList;
}

// FUNCTION: 0x0062A8A0
void CreatureAbilities::AddInstancesToStats(unsigned int abilityType, void *creature)
{
    AbilityInstanceList *instances = GetInstanceList(abilityType)->GetValueAddress();
    unsigned int count = instances->size();
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            AbilityInstance *instance = (*instances)[i];
            if (instance->abilityTemplate.Get() != 0 && (abilityType != 4 || instance->sourceItem.Get() != 0xffffffff))
            {
                unsigned int itemId = instance->sourceItem.Get();
                static_cast<CCCreature *>(creature)->stats.Get()->AddAbility(
                    instance->abilityTemplate.Get()->abilityId.Get(), abilityType, itemId);
            }
            ++i;
        } while (i < count);
    }
}

// FUNCTION: 0x0062A980
void CreatureAbilities::RemoveInstancesFromStats(unsigned int abilityType, void *creature)
{
    ECBase::ECDynArray<AbilityInstance *> *instances = GetInstanceList(abilityType)->GetValueAddress();
    unsigned int count = instances->size();
    for (unsigned int i = 0; i < count; ++i)
    {
        AbilityInstance *instance = (*instances)[i];
        if (instance != 0)
        {
            Ability *ability = instance->abilityTemplate.Get();
            if (ability != 0)
            {
                static_cast<CCCreature *>(creature)->stats.Get()->RemoveAbility(ability->abilityId.Get(), abilityType,
                                                                                0, 3);
            }
        }
    }
}

// FUNCTION: 0x0062AA20
bool CreatureAbilities::HasItemAbilitySource(int abilityId, void *itemTag, int itemId)
{
    AbilityInstance *ai = reinterpret_cast<AbilityInstance *>(this)->FindInList(
        abilityId, GetInstanceList(4)->GetValueAddress(), static_cast<ECString *>(itemTag));
    if (ai != 0)
    {
        SmartData::Attribute<unsigned int, ObjectIDMemberLookup> *source = &ai->sourceItem;
        if (source->Get() != 0xffffffff)
        {
            int want = itemId;
            if (want == -1 || source->Get() == static_cast<unsigned int>(want))
            {
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: 0x0062AA80
bool CreatureAbilities::CanUseItem(int abilityId, CCCreature *creature, ECString *tag)
{
    bool result = false;
    if (creature != 0)
    {
        AbilityInstance *ai = reinterpret_cast<AbilityInstance *>(this)->FindInList(
            abilityId, GetInstanceList(4)->GetValueAddress(), tag);
        if (ai != 0)
        {
            unsigned int id = ai->sourceItem.Get();
            CCItem *item = g_clientExoApp->GetItemById(id);
            if (item != 0)
            {
                result = creature->ForScript_CanUseItem(item);
            }
        }
    }
    return result;
}

// FUNCTION: 0x0062ACA0
bool CreatureAbilities::HasQuickslotFor(int abilityId, ECBase::ECString *itemTag)
{
    QuickbarMap &bar = quickbars[activeQuickbar];
    QuickbarMap::Iterator cursor((QuickbarMap::Iterator::UninitTag()));
    if (!bar.entries.empty())
    {
        cursor.it = bar.entries.begin();
        cursor.valid = true;
        do
        {
            QuickslotEntry *entry = bar.Value(cursor);
            if (entry && entry->abilityId == abilityId && (!itemTag || !itemTag->size() || *itemTag == entry->name))
                return true;
            if (!cursor.valid)
                break;
            ++cursor.it;
            if (cursor.it == bar.entries.end())
                break;
        } while (cursor.valid);
    }
    return false;
}

// FUNCTION: 0x0062AD80
int CreatureAbilities::NextFreeQuickslot(int from)
{
    QuickbarMap &bar = quickbars[activeQuickbar];
    QuickbarMap::Iterator cursor((QuickbarMap::Iterator::UninitTag()));
    if (bar.entries.empty())
    {
        cursor.valid = false;
    }
    else
    {
        cursor.it = bar.entries.begin();
        cursor.valid = true;
        if (bar.Key(cursor) > from)
            return from;
    }
    int last = 0;
    while (cursor.valid)
    {
        last = bar.Key(cursor);
        QuickbarMap::Iterator previous((QuickbarMap::Iterator::UninitTag()));
        previous.it = cursor.it;
        previous.valid = cursor.valid;
        ++cursor.it;
        if (cursor.it == bar.entries.end() || !cursor.valid)
            break;
        if (bar.Key(cursor) - bar.Key(previous) > 1 && from < bar.Key(cursor))
        {
            if (bar.Key(previous) + 1 > from)
                return bar.Key(previous) + 1;
            return from;
        }
    }
    if (last + 1 > from)
        return last + 1;
    return from;
}

// FUNCTION: 0x0062AF50
void CreatureAbilities::DetachInstanceCooldown(int abilityId, int type, ECString *tag)
{
    AbilityInstance *ai =
        reinterpret_cast<AbilityInstance *>(this)->FindInList(abilityId, GetInstanceList(type)->GetValueAddress(), tag);
    if (ai != 0)
    {
        ai->SetCooldownEntry(0);
    }
}

// FUNCTION: 0x0062AF90
AbilityInstance *CreatureAbilities::FindInstance(int abilityId, void *itemTag)
{
    unsigned int abilityType = GetAbilityType(abilityId, 0);
    if (abilityType == 0)
    {
        return 0;
    }
    return reinterpret_cast<AbilityInstance *>(this)->FindInList(
        abilityId, GetInstanceList(abilityType)->GetValueAddress(), static_cast<ECString *>(itemTag));
}

// From src/Game/0x0062AFD0_CreatureAbilities_SetInstanceError.cpp
// FUNCTION: 0x0062AFD0
void CreatureAbilities::SetInstanceError(int abilityId, int errorStrRef, ECString *itemTag)
{
    AbilityInstance *inst = FindInstance(abilityId, itemTag);
    if (inst != 0)
    {
        inst->isError.Set(errorStrRef != -1);
        inst->error.Set(errorStrRef);
    }
}

template <>
void __fastcall CreatureAbilities::DeleteAndClearMap<int, QuickslotEntry *>(std::map<int, QuickslotEntry *> &entries);

typedef QuickbarMap::Tree::_Mybase QuickbarTree;

template <> __declspec(noinline) void QuickbarTree::const_iterator::_Inc()
{
    _SCL_SECURE_VALIDATE(this->_Mycont != NULL);
    if (_Isnil(_Ptr))
    {
        _SCL_SECURE_OUT_OF_RANGE;
    }
    else if (!_Isnil(_Right(_Ptr)))
        _Ptr = _Min(_Right(_Ptr));
    else
    {
        _Nodeptr p;
        while (!_Isnil(p = _Parent(_Ptr)) && _Ptr == _Right(p))
            _Ptr = p;
        _Ptr = p;
    }
}

// FUNCTION: 0x0062B020
template <>
void __fastcall CreatureAbilities::DeleteAndClearMap<int, QuickslotEntry *>(std::map<int, QuickslotEntry *> &entries)
{
    for (std::map<int, QuickslotEntry *>::iterator it = entries.begin(); it != entries.end(); ++it)
    {
        delete it->second;
    }
    entries.clear();
}

static __declspec(noinline) void __fastcall EraseQuickslot(QuickbarMap *bar, void *, const int &key);

// FUNCTION: 0x0062B1E0
void CreatureAbilities::SaveQuickbars(Gff4::BlockRef *saveStruct)
{
    char setting;
    for (unsigned int barIndex = 0; barIndex < 5; ++barIndex)
    {
        QuickbarMap &bar = quickbars[barIndex];
        Gff4::BlockRef list;
        saveStruct->GetStructListField(&list, g_quickbarFieldIds[barIndex]);
        if (list.block)
        {
            list.ResizeList(bar.entries.size());
            unsigned int index = 0;
            QuickbarMap::Iterator cursor((QuickbarMap::Iterator::UninitTag()));
            if (bar.entries.empty())
            {
                cursor.valid = false;
            }
            else
            {
                cursor.it = bar.entries.begin();
                cursor.valid = true;
            }
            while (cursor.valid)
            {
                QuickslotEntry *entry = bar.Value(cursor);
                if (entry)
                {
                    Gff4::BlockRef item;
                    list.GetStructListElement(&item, index);
                    item.SetUInt32(0x3fb7, &entry->abilityId);
                    SaveQuickbarString(item, 0x3fb8, entry->name);
                    if (item.HasField(0x3fbf))
                    {
                        SaveQuickbarString(item, 0x3fbf, ECString(static_cast<ResRef *>(entry->resRef)->ToCString()));
                    }
                    if (item.HasField(0x3fcb))
                    {
                        setting = static_cast<char>(bar.Key(cursor));
                        item.SetInt8(0x3fcb, &setting);
                    }
                }
                bar.Next(cursor);
                ++index;
            }
        }
    }
    if (saveStruct->HasField(0x3fbd))
    {
        int active = activeQuickbar;
        saveStruct->SetUInt32(0x3fbd, &active);
    }
    if (saveStruct->HasField(0x3fbe))
    {
        setting = quickbarLocked.Get();
        saveStruct->SetInt8(0x3fbe, &setting);
    }
    if (saveStruct->HasField(0x3fc9))
    {
        setting = static_cast<char>(autoLevelUp.Get());
        saveStruct->SetInt8(0x3fc9, &setting);
    }
    if (saveStruct->HasField(0x3fd3))
        SaveQuickbarString(*saveStruct, 0x3fd3, GetModuleListWithCurrent());
    if (saveStruct->HasField(0x3fd4))
        SaveQuickbarString(*saveStruct, 0x3fd4, GetModuleOverrideListWithCurrent());
}

namespace
{
// 0x0062BCA0 (unnamed): delete the cursor's entry, erase it, invalidate the cursor
struct QuickbarSlots : QuickbarMap
{
    void Release(Iterator &cursor);
};

} // namespace

// The out-of-line DeleteAll AbilityChains::Clear (0x0062DA80) calls on g_guiAbilityRecords.
// FUNCTION: 0x0062B530 DeletingMap<unsigned int,Ability *>::DeleteAll

// FUNCTION: 0x0062BFA0
void CreatureAbilities::RemoveQuickslotsFor(int abilityId, ECString *itemTag)
{
    QuickbarMap &bar = quickbars[activeQuickbar];
    QuickbarMap::Iterator cursor((QuickbarMap::Iterator::UninitTag()));
    QuickslotArray *table = quickSlots.GetValueAddress();
    if (!bar.entries.empty())
    {
        cursor.it = bar.entries.begin();
        cursor.valid = true;
        do
        {
            QuickslotEntry *entry = bar.Value(cursor);
            if (entry && entry->abilityId == abilityId && (!itemTag || *itemTag == entry->name))
            {
                (*table)[bar.Key(cursor)].Set(0);
                static_cast<QuickbarSlots &>(bar).Release(cursor);
                if (bar.entries.empty())
                    return;
                cursor.it = bar.entries.begin();
                cursor.valid = true;
            }
            else
            {
                if (!cursor.valid)
                    return;
                ++cursor.it;
                if (cursor.it == bar.entries.end())
                    return;
            }
        } while (cursor.valid);
    }
}

// FUNCTION: 0x0062C0F0
void CreatureAbilities::ClearQuickslot(unsigned int slot)
{
    unsigned int index = slot;
    if (index > 0x31)
        return;
    QuickbarMap *bar = &quickbars[activeQuickbar];
    QuickslotArray *slots = quickSlots.GetValueAddress();
    _ReadWriteBarrier();
    (*slots)[index].Set(0);
    // The executable supplies the map in ECX and the key reference on the stack.
    typedef void(__thiscall * EraseSlot)(QuickbarMap *, const int &);
    EraseSlot eraseSlot = reinterpret_cast<EraseSlot>(&EraseQuickslot);
    eraseSlot(bar, reinterpret_cast<const int &>(slot));
}

// From src/Game/0x0062BFA0_CreatureAbilities_RemoveQuickslotsFor.cpp

namespace
{
void QuickbarSlots::Release(Iterator &cursor)
{
    if (cursor.valid)
    {
        delete cursor.it->second;
        entries.erase(cursor.it);
        cursor.valid = false;
    }
}

} // namespace

// FUNCTION: 0x0062C3D0
void CreatureAbilities::LoadQuickbars(Gff4::BlockRef *saveStruct)
{
    struct BarIter
    {
        unsigned int defaultDword;
        unsigned int fieldByteOffset;
    } state;
    unsigned char defaultByte;
    Map<int, QuickslotEntry *> *bar = quickbars;
    state.fieldByteOffset = 0;
    do
    {
        Gff4::BlockRef list;
        saveStruct->GetStructListField(
            &list, *(const unsigned int *)((unsigned int)g_quickbarFieldIds + state.fieldByteOffset));
        if (list.block != 0)
        {
            unsigned int index = 0;
            if (index < list.GetListCount())
            {
                state.defaultDword = 0;
                do
                {
                    Gff4::BlockRef elem;
                    list.GetStructListElement(&elem, index);
                    int entryId = (int)elem.GetRawDword(0x3fb7, &state.defaultDword);
                    if (entryId != 0)
                    {
                        QuickslotEntry *entry = new QuickslotEntry;
                        entry->abilityId = entryId;
                        entry->name.Assign(elem.GetWideStringPointer(0x3fb8, (const wchar_t *)0));
                        entry->resRef.SetFromWideCString(elem.GetWideStringPointer(0x3fbf, (const wchar_t *)0));
                        int slot = (int)index;
                        if (elem.HasField(0x3fcb))
                        {
                            unsigned int fallback = 0;
                            unsigned char savedSlot = elem.GetUInt8(0x3fcb, (unsigned char *)&fallback);
                            slot = (int)(char)savedSlot;
                        }
                        bar->entries.insert(std::pair<const int, QuickslotEntry *>(slot, entry));
                        quickslotsDirty = true;
                    }
                    ++index;
                } while (index < list.GetListCount());
            }
        }
        ++bar;
        state.fieldByteOffset += 4;
    } while (state.fieldByteOffset < 0x14);

    if (saveStruct->HasField(0x3fbd))
    {
        unsigned int fallback = (unsigned int)activeQuickbar;
        int v = (int)saveStruct->GetRawDword(0x3fbd, &fallback);
        if (v < 5)
        {
            activeQuickbar = v;
        }
    }

    if (saveStruct->HasField(0x3fbe))
    {
        defaultByte = quickbarLocked.Get();
        quickbarLocked.Set(saveStruct->GetUInt8(0x3fbe, &defaultByte) != 0);
    }

    if (saveStruct->HasField(0x3fc9))
    {
        defaultByte = (unsigned char)autoLevelUp.Get();
        autoLevelUp.Set((int)(char)saveStruct->GetUInt8(0x3fc9, &defaultByte));
    }

    if (saveStruct->HasField(0x3fd3))
    {
        unsigned int fallback = 0;
        moduleList = saveStruct->GetStringById(0x3fd3, *(const ECBase::ECString *)&fallback);
    }

    if (saveStruct->HasField(0x3fd4))
    {
        state.defaultDword = 0;
        moduleOverrideList = saveStruct->GetStringById(0x3fd4, *(const ECBase::ECString *)&state.defaultDword);
    }
}

// The pointer-valued lookup is the folded body at 0x0051F4F0.
template <> inline __declspec(noinline) Ability *&Map<unsigned int, Ability *>::FindValue(const unsigned int &key)
{
    Tree::iterator found;
    found = entries.find(key);
    return found != entries.end() ? found->second : defaultValue;
}

// FUNCTION: 0x0062C730
Ability *GuiAbilityRecords::Find(unsigned int row)
{
    Ability *result = 0;
    if (g_guiAbilityRecords.entries.find(row) != g_guiAbilityRecords.entries.end())
        return g_guiAbilityRecords.FindValue(row);
    unsigned int id;

    struct
    {
        int guiType, useType;
        float upkeepCost;
        int showInCharGen;
        unsigned char guiFlag;

        int prerequisiteLevel, nameStrRef, prerequisiteValue, descriptionStrRef, column07342EA2, tooltipStrRef;
        float cost;
        int conditions;
        float cooldown;
        int prerequisiteAttribute, abilityType;
    } fields;
    struct
    {
        int prerequisiteAbility, targetType;
    } extra;
    fields.cooldown = 0.0;
    fields.cost = 0.0;
    fields.abilityType = -1;
    fields.upkeepCost = 0.0;
    fields.useType = -1;
    extra.targetType = -1;
    extra.prerequisiteAbility = -1;
    fields.prerequisiteLevel = -1;
    fields.prerequisiteAttribute = -1;
    fields.prerequisiteValue = -1;
    fields.guiType = -1;
    fields.nameStrRef = -1;
    fields.descriptionStrRef = -1;
    fields.tooltipStrRef = -1;
    fields.showInCharGen = -1;
    fields.guiFlag = 0;
    fields.conditions = -1;
    fields.column07342EA2 = -1;

    ECBase::ECString label;
    {
        ECBase::ECString icon;
        id = row;
        if (!g_rules->GetInt(1, id, 0xe1a8f4ea, &fields.abilityType))
            goto finished;
        if (g_rules->GetInt(1, id, 0xacefc4c2, &fields.useType) &&
            g_rules->GetInt(1, id, 0x0f642429, &extra.targetType) &&
            g_rules->GetInt(1, id, 0xece22f72, &fields.showInCharGen) &&
            g_rules->GetString(1, id, 0xb49ca166, &label) && g_rules->GetString(1, id, 0xbcddb871, &icon) &&
            g_rules->GetInt(1, id, 0x04d6c80a, &extra.prerequisiteAbility) &&
            g_rules->GetInt(1, id, 0xe17ef364, &fields.prerequisiteLevel) &&
            g_rules->GetInt(1, id, 0xb15c2b51, &fields.prerequisiteAttribute) &&
            g_rules->GetInt(1, id, 0x7cfe85d1, &fields.prerequisiteValue) &&
            g_rules->GetInt(1, id, 0xde32796d, &fields.guiType) &&
            g_rules->GetInt(1, id, 0xb1caee1d, &fields.conditions) &&
            g_rules->GetInt(1, id, 0x07342ea2, &fields.column07342EA2) &&
            g_rules->GetFloat(1, id, 0x17f393ba, &fields.cooldown) &&
            g_rules->GetFloat(1, id, 0xf03d763e, &fields.cost) &&
            g_rules->GetFloat(1, id, 0x277e5e68, &fields.upkeepCost) &&
            g_rules->GetBool(0x6f, fields.guiType, 0x9c01305e, &fields.guiFlag) &&
            g_rules->GetInt(1, id, 0x3273f70d, &fields.nameStrRef) &&
            g_rules->GetInt(1, id, 0x50a903b6, &fields.descriptionStrRef) &&
            g_rules->GetInt(1, id, 0xca603b31, &fields.tooltipStrRef))
        {
            result = new Ability;
            Ability *ability = result;
            ability->abilityId.Set(id);
            ability->m068.Set(fields.abilityType);
            ability->m168.Set(extra.prerequisiteAbility);
            ability->m178.Set(fields.prerequisiteLevel);
            ability->m188.Set(fields.prerequisiteAttribute);
            ability->m198.Set(fields.prerequisiteValue);
            ability->type.Set(fields.guiType);
            ability->m0F8.Set(fields.conditions);
            ability->m108.Set(fields.column07342EA2);
            ability->m118.Set(fields.cooldown);
            ability->m128.Set(fields.cost);
            ability->m138.Set(fields.upkeepCost);
            ability->m088.Set(fields.showInCharGen);
            bool guiFlag;
            memcpy(&guiFlag, &fields.guiFlag, sizeof(guiFlag));
            ability->m098.Set(guiFlag);
            ability->m078.Set(fields.useType);
            switch ((unsigned)fields.useType - 1)
            {
            case 0:
            case 1:
            case 2:
            case 3:
                break;
            default:
                ability->m078.Set(1);
            }
            ability->m0A8.Set(label);
            ability->m1C8.Set(fields.nameStrRef);
            ability->m1D8.Set(fields.descriptionStrRef);
            ability->m1E8.Set(fields.tooltipStrRef);
            ability->m0D0.Set(icon);
            g_guiAbilityRecords.entries.insert(std::make_pair(id, ability));
        }
    }
finished:
    return result;
}

// FUNCTION: 0x0062CD20
unsigned int GuiAbilityRecords::FindPrereqRoot(unsigned int abilityId, int maxSteps)
{
    Ability *ability = Find(abilityId);
    if (ability == 0)
        return abilityId;

    int steps = maxSteps;
    while (ability != 0)
    {
        if (steps == 0)
            break;
        if (ability->m168.Get() == 0)
            break;
        --steps;
        abilityId = ability->m168.Get();
        ability = Find(abilityId);
    }
    return abilityId;
}

// From src/Core/0x0062CDF0_AbilityTreeNode_FreeChildren.cpp
// FUNCTION: 0x0062CDF0
void AbilityTreeNode::FreeChildren(char keepBuffer)
{
    std::vector<ECBase::ECDynArray<void *> *> &nodes =
        *reinterpret_cast<std::vector<ECBase::ECDynArray<void *> *> *>(&children);
    unsigned int count = (unsigned int)nodes.size();
    for (unsigned int i = 0; i < count; ++i)
    {
        ECBase::ECDynArray<void *> *v = nodes[i];
        delete v;
    }
    if (keepBuffer != 0)
    {
        nodes.clear();
        std::vector<ECBase::ECDynArray<void *> *>().swap(nodes);
    }
    else
    {
        nodes.resize(0, 0);
    }
}

namespace Destroyer
{
__forceinline void Add(std::list<DestroyerHelperBase *> *helpers, DestroyerHelperBase *helper)
{
    helpers->push_back(helper);
}

// FUNCTION: 0x0062CF10
void __fastcall AddAbilityInstance(std::list<DestroyerHelperBase *> *helpers, void *, AbilityInstance *instance)
{
    Add(helpers, new DestroyerHelper<AbilityInstance>(instance));
}
} // namespace Destroyer

// FUNCTION: 0x0062CF60
void CreatureAbilities::RemoveAbility(int abilityId, int type, void *tag)
{
    SmartData::Attribute<AbilityInstanceList, SmartData::IndexedPointerMemberLookup> *list = GetInstanceList(type);
    ECString *itemTag = static_cast<ECString *>(tag);
    AbilityInstance *instance =
        reinterpret_cast<AbilityInstance *>(this)->FindInList(abilityId, list->GetValueAddress(), itemTag);
    tag = instance;
    if (instance != 0)
    {
        if (type == 4 && HasQuickslotFor(abilityId, itemTag))
        {
            instance->ResetAttributes();
            return;
        }
        RemoveQuickslotsFor(abilityId, itemTag);
        list->GetValueAddressForChange()->RemoveValue(*reinterpret_cast<AbilityInstance **>(&tag));
        list->NotifyObservers();
        EclipseGame *game = EclipseGame::Get();
        // The helper takes the queue in ECX and the ability on the stack.
        typedef void(__thiscall * QueueAbility)(std::list<Destroyer::DestroyerHelperBase *> *, AbilityInstance *);
        QueueAbility enqueue = reinterpret_cast<QueueAbility>(&Destroyer::AddAbilityInstance);
        enqueue(reinterpret_cast<std::list<Destroyer::DestroyerHelperBase *> *>(&game->pending.list260), instance);
    }
}

// FUNCTION: 0x0062D000
void AbilityTreeNode::DestroyChildren()
{
    ECBase::ECDynArray<AbilityTreeNode *> &nodes = children;
    const int count = nodes.InlineSize();
    for (int i = 0; i < count; ++i)
    {
        nodes[i]->DestroyChildren();
    }
    FreeChildren(0);
}

// FUNCTION: 0x0062D380
CreatureAbilities::~CreatureAbilities()
{
    spells.GetValueAddress()->DestroyAll(0);
    talents.GetValueAddress()->DestroyAll(0);
    skills.GetValueAddress()->DestroyAll(0);
    talentChains.GetValueAddress()->DestroyAll(0);
    spellChains.GetValueAddress()->DestroyAll(0);
    skillChains.GetValueAddress()->DestroyAll(0);
    itemAbilities.GetValueAddress()->DestroyAll(0);
    for (int i = 0; i < 5; ++i)
        DeleteAndClearMap(quickbars[i].entries);
}

static __forceinline void AddCPS1FieldInline(Gff4::Template &t, unsigned int fieldId, unsigned int typeWord)
{
    t.AddField(fieldId, Gff4::FieldType(typeWord));
}

// FUNCTION: 0x0062D550
void CCCreatureStats::DefineCPS1Schema(Gff4::Template *templateDef, Gff4::RootedFile *file)
{
    SaveSchema_Fields(templateDef, file);
    Gff4::Template local(0x31535143);
    AddCPS1FieldInline(local, 0x3fb7, 4);
    AddCPS1FieldInline(local, 0x3fb8, 0xe);
    AddCPS1FieldInline(local, 0x3fbf, 0xe);
    AddCPS1FieldInline(local, 0x3fcb, 1);
    unsigned int ref = file->AddTemplate(&local) | 0xc0000000;
    for (unsigned int i = 0; i < 5; ++i)
    {
        AddCPS1FieldInline(*templateDef, g_quickbarFieldIds[i], ref);
    }
    AddCPS1FieldInline(*templateDef, 0x3fbd, 4);
    AddCPS1FieldInline(*templateDef, 0x3fbe, 1);
    AddCPS1FieldInline(*templateDef, 0x3fc9, 1);
    AddCPS1FieldInline(*templateDef, 0x3fd3, 0xe);
    AddCPS1FieldInline(*templateDef, 0x3fd4, 0xe);
}

// FUNCTION: 0x0062D6D0
unsigned int CCCreatureStats::BuildCPS1Template(void *file)
{
    Gff4::Template t(0x31535043);
    CCCreatureStats::DefineCPS1Schema(&t, (Gff4::RootedFile *)file);
    return ((Gff4::RootedFile *)file)->AddTemplate(&t);
}

// From src/Game/0x0062E680_CreatureAbilities_RebuildMovieQuickSlots.cpp
// the slot vector's size() is an out-of-line call (0x005DE880) here without poisoning vector COMDATs.
static __forceinline std::vector<CreatureAbilities::QuickslotAttribute>::size_type QuickslotVectorSize(
    const CreatureAbilities::QuickslotArray *v)
{
    __pragma(inline_depth(0)) std::vector<CreatureAbilities::QuickslotAttribute>::size_type n = v->size();
    __pragma(inline_depth(255)) return n;
}

// FUNCTION: 0x0062D760
void CreatureAbilities::AddOrUpdateInstance(int abilityId, int type, unsigned int itemId, void *cooldown)
{
    Ability *ability = GuiAbilityRecords::Find(abilityId);
    if (!ability)
        return;

    ECBase::ECDynArray<AbilityInstance *> *instances = GetInstanceList(type)->GetValueAddress();
    ECBase::ECString itemTag;
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    if (item)
        itemTag = item->tagText;

    AbilityInstance *instance = reinterpret_cast<AbilityInstance *>(this)->FindInList(abilityId, instances, &itemTag);
    if (!instance)
    {
        instance = new AbilityInstance();
        SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup> *list =
            GetInstanceList(type);
        ECBase::ECDynArray<AbilityInstance *> *values = list->GetValueAddressForChange();
        values->push_back(instance);
        list->NotifyObservers();
    }

    instance->abilityTemplate.Set(ability);
    instance->itemIcon.Set(*ability->m0D0.GetValueAddress());
    if (item)
    {
        instance->sourceItem.Set(itemId);
        instance->sourceItemTag.Set(item->tagText);
        instance->refTemplate.Set(item->wsA);
        instance->itemIcon.Set(item->iconName);
        TlkString *itemName = item->nameAttribute.GetValueAddress();
        instance->sourceItemName.Set(*itemName->GetText());
    }
    instance->SetCooldownEntry(static_cast<CooldownEntry *>(cooldown));
}

// FUNCTION: 0x0062D960
AbilityInstance *AbilityChains::CreateAbilityInstance(unsigned int abilityId, int hint, const ECBase::ECString &itemTag,
                                                      ResRef *resRef)
{
    AbilityInstance *result = 0;
    hint = GetAbilityType(abilityId, hint);
    Ability *found = GuiAbilityRecords::Find(abilityId);
    if (found != 0)
    {
        result = new AbilityInstance();
        result->abilityTemplate.Set(found);
        result->sourceItemTag.Set(itemTag);
        result->refTemplate.GetValueAddress()->Assign(resRef->ToCString());
        result->refTemplate.NotifyObservers();
        reinterpret_cast<AbilityInstance *>(this)->ReadItemDisplay(result, resRef);
        SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>, SmartData::IndexedPointerMemberLookup> *list =
            reinterpret_cast<CreatureAbilities *>(this)->GetInstanceList(hint);
        list->GetValueAddress()->push_back(result);
        list->NotifyObservers();
    }
    return result;
}

__forceinline AbilityChains::AbilityChains(Ability *const &ability) : AbilityTreeNode(ability)
{
}

// FUNCTION: 0x0062DA80
void AbilityChains::Clear()
{
    g_guiAbilityRecords.DeleteAll();
    s_skillRoot.DestroyChildren();
    s_spellRoot.DestroyChildren();
    s_talentRoot.DestroyChildren();
    s_built = 0;
}

static __forceinline Ability *&CurrentAbility(ECBase::ECList<Ability *> *list,
                                              const ECBase::ECList<Ability *>::Cursor *__restrict cursor)
{
    if (cursor->second)
    {
        return *cursor->first;
    }
    return list->defaultValue;
}

// FUNCTION: 0x0062DAB0
AbilityChains *AbilityChains::CreateNode(Ability *ability)
{
    AbilityChains *result = new AbilityChains(ability);
    AbilityTreeNode *node = result;
    if (result != 0)
    {
        children.push_back(node);
    }
    return result;
}

static __forceinline bool CanWalkAbility(Ability *ability, CCCreatureStats *stats, C2DASource *table, unsigned int mask)
{
    if ((mask & ability->m088.Get()) == 0)
    {
        return false;
    }
    if (ability->type.Get() == 12 && !stats->HasAbility(ability->abilityId.Get(), 0))
    {
        return false;
    }
    int value = 0;
    if (table != 0)
    {
        if (table->GetIntByRowId(ability->type.Get(), 0xd97c90c5, &value) && (value & 1) &&
            !stats->creature->ForScript_IsHumanoid())
        {
            return false;
        }
    }
    int prerequisite = 0;
    if (table != 0)
    {
        if (table->GetIntByRowId(ability->type.Get(), 0x9bedd4a7, &prerequisite) && prerequisite != 0 &&
            !stats->HasAbility(prerequisite, 0))
        {
            return false;
        }
    }
    unsigned char required = 0;
    if (table != 0)
    {
        if (table->GetBoolByRowId(ability->type.Get(), 0x6ccfcddc, &required) && required != 0 &&
            !stats->HasAbility(ability->abilityId.Get(), 0))
        {
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x0062DB40
void AbilityChains::AddNodeRecursive(ECBase::ECList<Ability *> *list, int depth)
{
    if (list != 0)
    {
        typedef ECBase::ECList<Ability *>::Cursor Cursor;
        Cursor it;
        Cursor erased;
        int parentId;
        if (data == 0)
            parentId = 0;
        else
            parentId = data->abilityId.Get();

        list->GetFirst(&it);
        while (it.second)
        {
            Ability *ability = CurrentAbility(list, &it);
            if (ability == 0 || ability->m168.Get() != parentId)
            {
                list->GetNext_0xC(&it);
            }
            else
            {
                CreateNode(ability);
                erased.first = it.first;
                erased.second = it.second;
                list->GetNext_0xC(&it);
                list->erase(&erased);
            }
        }
        if (data != 0)
        {
            data->m1F8.Set(depth);
            if (data->type.Get() != 12)
                depth = depth + 1;
        }
        int count = children.InlineSize();
        for (int index = 0; index < count; ++index)
        {
            static_cast<AbilityChains *>(children[index])->AddNodeRecursive(list, depth);
        }
    }
}

// FUNCTION: 0x0062DCD0
void AbilityChains::Walk(CCCreatureStats *stats, AbilityChainList *chain, int *out, int depth, unsigned int mask)
{
    static bool s_justClosed;
    bool hasGui = data != 0 && data->type.Get() != 12;
    AbilityGUIInfo *gui;
    if (hasGui)
        gui = new AbilityGUIInfo;
    if (hasGui)
    {
        AbilityGUIInfo *record = gui;
        gui->attr58.Set(data);
        gui->attr68.Set(*out);
        gui->attr78.Set(depth);
        if (stats->HasAbility(data->abilityId.Get(), 0))
        {
            gui->attr88.Set(1);
        }
        else if (stats->IsAbilityAvailable(data->abilityId.Get()))
        {
            gui->attr88.Set(2);
        }
        else
        {
            gui->attr88.Set(3);
        }
        chain->GetValueAddress()->push_back(record);
        gui->attr98.Set(static_cast<AbilityInstance *>(stats->GetAbilityGuiInfo(data->abilityId.Get(), 0)));
    }

    unsigned int count = children.RawFirst() == 0 ? 0 : (unsigned int)(children.RawLast() - children.RawFirst());
    s_justClosed = false;
    C2DASource *table = g_rules->gdaStore->FindTable(0x6f);
    for (unsigned int i = 0; i < count; ++i)
    {
        Ability *ability = children[i]->data;
        if (!CanWalkAbility(ability, stats, table, mask))
            continue;
        int nextDepth = depth;
        if (hasGui)
        {
            nextDepth = depth + 1;
        }
        if (s_justClosed)
        {
            *out += 1;
            s_justClosed = false;
        }
        static_cast<AbilityChains *>(children[i])->Walk(stats, chain, out, nextDepth, mask);
        s_justClosed = true;
    }
}

// FUNCTION: 0x0062E050
void AbilityChains::Build()
{
    if (s_built == 0)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(1);
        int colA = table->FindColumn(0x66fbc936);
        int colB = table->FindColumn(0xde32796d);
        int colC = table->FindColumn(0xacefc4c2);
        Core::ListQueue<Ability *> skills(0);
        Core::ListQueue<Ability *> spells(0);
        Core::ListQueue<Ability *> talents(0);
        int a = -1;
        int b = -1;
        int c = -1;
        int rows = table->vf14();
        bool ok = true;
        int row = 0;
        if (rows > 0)
        {
            do
            {
                if (!ok)
                    break;
                ok = table->GetIntByIndices(row, colA, &a) && table->GetIntByIndices(row, colB, &b) &&
                     table->GetIntByIndices(row, colC, &c);
                if (ok && a > 0 && c != 0)
                {
                    Ability *ability = GuiAbilityRecords::Find(a);
                    if (ability != 0)
                    {
                        switch (ability->m068.Get())
                        {
                        case 1:
                            talents.push_back(ability);
                            break;
                        case 2:
                            spells.push_back(ability);
                            break;
                        case 3:
                            skills.push_back(ability);
                            break;
                        }
                    }
                }
                ++row;
            } while (row < rows);
        }
        static_cast<AbilityChains *>(&s_talentRoot)->AddNodeRecursive(&talents, 1);
        static_cast<AbilityChains *>(&s_skillRoot)->AddNodeRecursive(&skills, 1);
        static_cast<AbilityChains *>(&s_spellRoot)->AddNodeRecursive(&spells, 1);
        s_built = 1;
    }
}

typedef ECBase::ECDynArray<QueuedAbility> ChainEntries;

// FUNCTION: 0x0062E2C0
ChainEntries AbilityChains::CollectEntriesNotIn(ChainEntries *list, ChainEntries *previous)
{
    ChainEntries result(0);
    if (!previous->IsEmpty())
    {
        result.Reserve(previous->InlineSize());
        for (unsigned int i = 0; i < previous->size(); ++i)
        {
            if (!list->Contains((*previous)[i]))
            {
                QueuedAbility &entry = (*previous)[i];
                if (result.IndexOf(entry) == -1)
                    result.push_back(entry);
            }
        }
    }
    return result;
}

static __forceinline ECBase::ECString *QueuedItemTag(unsigned int itemId)
{
    ECBase::ECString *tag = 0;
    if (itemId != -1)
    {
        CCItem *item = g_clientExoApp->GetItemById(itemId);
        if (item)
            tag = &item->tagText;
    }
    return tag;
}

// FUNCTION: 0x0062E460
CreatureAbilities::CreatureAbilities()
    : quickbarLocked(false), quickSlots(QuickslotArray(0)), quickslotsDirty(true), autoLevelUp(0),
      spells(AbilityInstanceList(0)), talents(AbilityInstanceList(0)), skills(AbilityInstanceList(0)),
      itemAbilities(AbilityInstanceList(0)), talentChains(ECBase::ECDynArray<AbilityGUIInfo *>(0)),
      spellChains(ECBase::ECDynArray<AbilityGUIInfo *>(0)), skillChains(ECBase::ECDynArray<AbilityGUIInfo *>(0)),
      lastQueuedAbilities(0), activeQuickbar(0)
{
    quickSlots.GetValueAddress()->Resize(0x32);
    quickSlots.NotifyObservers();
}

template __declspec(noinline) void QuickbarTree::_Erase(_Nodeptr);

// FUNCTION: 0x0062E680
void CreatureAbilities::RebuildMovieQuickSlots()
{
    if (quickslotsDirty)
    {
        QuickslotArray *slots = quickSlots.GetValueAddress();
        QuickbarMap *bar = &quickbars[activeQuickbar];
        unsigned int idx = 0;
        if (QuickslotVectorSize(slots) > idx)
        {
            do
            {
                AbilityInstance *value = 0;
                int key = (int)idx;
                QuickbarMap::Tree::iterator it;
                it = bar->entries.find(key);
                QuickbarMap *fallback = bar;
                QuickbarMap::Tree::iterator end = fallback->entries.end();
                QuickslotEntry *e = *(it != end ? &it->second : &fallback->defaultValue);
                if (e != 0 && e->abilityId != 0)
                {
                    value = FindInstance(e->abilityId, &e->name);
                    if (value == 0)
                    {
                        if (e->resRef.IsNotEmpty())
                        {
                            value = reinterpret_cast<AbilityChains *>(this)->CreateAbilityInstance(
                                e->abilityId, 0, e->name, reinterpret_cast<ResRef *>(&e->resRef));
                        }
                    }
                }
                (*slots)[idx].Set(value);
                idx = idx + 1;
            } while (idx < QuickslotVectorSize(slots));
        }
        quickslotsDirty = false;
    }
}

// FUNCTION: 0x0062E7D0
void CreatureAbilities::RefreshReadyFlags(QueuedAbilityList *list)
{
    for (unsigned int i = 0; i < list->size(); ++i)
    {
        int id = (*list)[i].abilityId;
        AbilityInstance *ability = FindInstance(id, QueuedItemTag((*list)[i].itemId));
        if (ability)
        {
            float time = ability->cooldownEntry ? ability->cooldownEntry->timeLeft.Get() : 0.0f;
            ability->pendingActivation.Set(time == 0.0f && ability->status.Get() == 0 && ability->isError.Get() == 0 &&
                                           ability->isWarning.Get() == 0);
        }
    }
    QueuedAbilityList removed = AbilityChains::CollectEntriesNotIn(list, &lastQueuedAbilities);
    for (unsigned int j = 0; j < removed.InlineSize(); ++j)
    {
        int id = removed[j].abilityId;
        AbilityInstance *ability = FindInstance(id, QueuedItemTag(removed[j].itemId));
        if (ability)
            ability->pendingActivation.Set(0);
    }
    lastQueuedAbilities = *list;
}

template __declspec(noinline) void std::vector<QueuedAbility>::push_back(const QueuedAbility &);

// FUNCTION: 0x0062E9C0
void AbilityChains::Find(CCCreatureStats *stats, int kind, int mask)
{
    CreatureAbilities *abilities = stats->creatureAbilities;
    if (abilities == 0)
    {
        return;
    }
    Build();
    AbilityChainList *chain;
    AbilityTreeNode *root;
    switch (kind)
    {
    case 1:
        root = &s_talentRoot;
        chain = &abilities->talentChains;
        break;
    case 2:
        root = &s_spellRoot;
        chain = &abilities->spellChains;
        break;
    case 3:
        root = &s_skillRoot;
        chain = &abilities->skillChains;
        break;
    default:
        return;
    }
    chain->GetValueAddress()->DestroyAll(0);
    int index = 0;
    static_cast<AbilityChains *>(root)->Walk(stats, chain, &index, 0, mask);
    chain->NotifyObservers();
}

unsigned char AbilityChains::s_built;

static __forceinline unsigned int GetGff4FieldOffset(const Gff4::Field *field)
{
    return field->offset;
}

// FUNCTION: 0x0062A040
void Gff4::Block::WriteByte(unsigned int offset, unsigned char *value)
{
    ((unsigned char *)data)[offset] = *value;
}

// FUNCTION: 0x0062A060
void *__cdecl Gff4::Block::GetBlockData(void *file, unsigned int offset)
{
    const Block *block = static_cast<const Block *>(file);
    const Block *child = 0;
    if (block->FindChild(offset, &child))
    {
        return (char *)child->data + 4;
    }
    return 0;
}

// FUNCTION: 0x0062A090
void Gff4::BlockRef::SetInt8(unsigned int fieldId, char *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        unsigned int t = field->typeWord;
        bool neg = ((t >> 31) & 1) != 0;
        if (neg)
            return;
        bool f29 = ((t >> 29) & 1) != 0;
        if (f29)
            return;
        bool f30 = ((t >> 30) & 1) != 0;
        if (f30)
            return;
        if ((t & 0xffff) == 1)
        {
            block->WriteByte(GetGff4FieldOffset(field) + blockOffset, (unsigned char *)value);
        }
    }
}

// FUNCTION: 0x0062A180
void *Gff4::Block::GetBlockDataChecked(unsigned int offset, TypeWord typeWord)
{
    if (offset + 4 <= this->size)
    {
        return GetBlockData(this, offset);
    }
    return 0;
}

// FUNCTION: 0x0062A1A0
unsigned char Gff4::Block::ReadByte(void *file, unsigned int offset)
{
    Gff4::Block *block = (Gff4::Block *)file;
    return ((unsigned char *)block->data)[offset];
}

// FUNCTION: 0x0062A260
const wchar_t *Gff4::BlockRef::GetWideStringPointer(unsigned int fieldId, const wchar_t *const &defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        return static_cast<const wchar_t *>(block->GetBlockDataChecked(
            blockOffset + GetGff4FieldOffset(field), reinterpret_cast<const TypeWord &>(field->typeWord)));
    }
    return defaultValue;
}

// FUNCTION: 0x0062AB60
unsigned char Gff4::BlockRef::GetUInt8(unsigned int fieldId, unsigned char *defaultValue)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(fieldId));
    if (field != 0)
    {
        return block->ReadByteChecked(blockOffset + GetGff4FieldOffset(field),
                                      reinterpret_cast<const TypeWord &>(field->typeWord));
    }
    return *defaultValue;
}

// FUNCTION: 0x0062E250 SmartData::ArrayFromText<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> > >

// FUNCTION: 0x0062CD70 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray<SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >

// FUNCTION: 0x0062CDD0 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::operator=

// FUNCTION: 0x0062D160 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::Resize

// FUNCTION: 0x0062D2A0 ECBase::ECDynArray<QueuedAbility>::ECDynArray<QueuedAbility>

// FUNCTION: 0x0062B0C0 ECBase::ECDynArray<QueuedAbility>::Contains

// FUNCTION: 0x0062B140 ECBase::ECDynArray<QueuedAbility>::IndexOf

// FUNCTION: 0x0062A120 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>

// FUNCTION: 0x0062B630 SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0062B6B0
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance *> >::GetMemberName(
    ECBase::ECDynArray<AbilityInstance *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0062B730 SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0062B750
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance *> >::GetValue()
{
    AbilityInstance **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x0062B790 SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator
// FUNCTION: 0x0062B7C0 SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0062B840
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo *> >::GetMemberName(
    ECBase::ECDynArray<AbilityGUIInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0062B8C0 SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x0062B8E0 SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0062B910
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityGUIInfo *> >::GetValue()
{
    AbilityGUIInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x0062B9E0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute
// FUNCTION: 0x0062BA50 SmartData::operator==<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>
// FUNCTION: 0x0062BB40 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName
// FUNCTION: 0x0062BB60 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x0062BB90
template <>
void *SmartData::ArrayMemberIteratorImpl<
    ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> > >::GetValue()
{
    return (void *)&(*container)[index];
}

// FUNCTION: 0x0062D060 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x0062D0E0 ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >::ECDynArray
// FUNCTION: 0x0062D1A0 SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x0062D220 SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute
// FUNCTION: 0x0062D310 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Set
// FUNCTION: 0x0062E3D0 SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

namespace SmartData
{
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityGUIInfo *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityInstance *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}
template <>
bool ArrayMemberIteratorImpl<ECBase::ECDynArray<Attribute<AbilityInstance *, PointerMemberLookup> > >::IsValid()
{
    return index >= 0 && index < (int)container->size();
}
} // namespace SmartData
