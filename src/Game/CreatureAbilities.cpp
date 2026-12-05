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

// Specialized in src/Core/ECDynArray.cpp (0x0062D2A0, default element {0, -1}).
template <> ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int count);

namespace Destroyer
{
void __fastcall AddAbilityInstance(std::list<DestroyerHelperBase *> *helpers, void *, AbilityInstance *instance);

} // namespace Destroyer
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

// FUNCTION: 0x004E7DE0 ECBase::ECDynArray<std::pair<unsigned int,unsigned int>>::operator=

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

template <> inline __declspec(noinline) ECBase::ECString *SmartData::Attribute<ECBase::ECString>::GetValueAddress()
{
    return &this->value;
}

static __forceinline std::vector<AbilityInstance *>::size_type AbilityInstanceVectorSize(
    const ECBase::ECDynArray<AbilityInstance *> *v)
{
    __pragma(inline_depth(0)) std::vector<AbilityInstance *>::size_type n = v->size();
    __pragma(inline_depth(255)) return n;
}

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

static __forceinline Elem8 &QueuedEntry(QueuedAbilityList &entries, unsigned int index)
{
    return index < entries.InlineSize() ? entries.CheckedAt(index) : AbilityChains::s_outOfRangeEntry;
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
        int id = QueuedEntry(*list, i).first;
        AbilityInstance *ability = FindInstance(id, QueuedItemTag(QueuedEntry(*list, i).second));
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
        int id = QueuedEntry(removed, j).first;
        AbilityInstance *ability = FindInstance(id, QueuedItemTag(QueuedEntry(removed, j).second));
        if (ability)
            ability->pendingActivation.Set(0);
    }
    lastQueuedAbilities = *list;
}
