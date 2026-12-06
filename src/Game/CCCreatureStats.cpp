// The original translation unit of the object 0x00719990..0x0071F620 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#define NOMINMAX

#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "CCCreatureStats.h"
#include "CRules.h"
#include "CCCreature.h"
#include "CCCreatureAppearance.h"
#include "Equipment.h"
#include "CCItem.h"
#include "CItem.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CGameEffect.h"
#include "CResGFF.h"
#include "CScriptEvent.h"
#include "CDataArrays.h"
#include "Command.h"
#include "CommandParameterBlock.h"
#include "CooldownManager.h"
#include "CreatureAbilities.h"
#include "CreatureProperty.h"
#include "CCreatureAttribute.h"
#include "Ability.h"
#include "AbilityChains.h"
#include "AbilityInstance.h"
#include "Abilities.h"
#include "AIMaster.h"
#include "EffectsHolder.h"
#include "GuiAbilityRecords.h"
#include "LocString.h"
#include "QuickslotEntry.h"
#include "ECStack.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Gff4/BlockRef.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include <intrin.h>
#include <new>
#include "CCModule.h"
#include "CResRef.h"
#include "TutorialControl.h"
#include "ECBase/ECDynArrayOps.h"
#include "CreatureProperties.h"
#include "Gff4/Field.h"
#include "CreaturePropertyDepletable.h"
#include "Gff4/FieldIds.h"
#include <xstring>
#include "TwoDimArrayCache.h"
#include "AppearanceCache.h"
#include "CooldownEntry.h"
#include "CScriptLocation.h"
#include "GUI/GUILoading.h"
#include "SetFullScreenGUIMessage.h"
#include "WorldMap.h"
#include "CVirtualMachine.h"
#include "ClientScriptCommand.h"
#include <algorithm>

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<unsigned short> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

template <class T> void ECBase::ECDynArray<T>::append(const ECDynArray *other)
{
    size_t extra = 0;
    size_t current = this->InlineSize();
    extra = other->InlineSize();
    this->reserve(current + extra);
    this->insert(this->end(), other->begin(), other->end());
}

#pragma intrinsic(_ReadWriteBarrier)
#ifdef GetObject
#undef GetObject
#endif
#ifdef GetClassName
#undef GetClassName
#endif

// The array has no destructor work beyond the vector's out-of-line cleanup.

template __declspec(noinline) void std::vector<QueuedAbility>::push_back(const QueuedAbility &value);

template __declspec(noinline) std::pair<std::list<Command *>::iterator, bool>::pair();

template __declspec(noinline) int &stdext::hash_map<ECBase::ECString, int>::operator[](const ECBase::ECString &key);

template __declspec(noinline) StringMap<int, ECBase::ECString>::Map::iterator StringMap<
    int, ECBase::ECString>::Map::_Mybase::lower_bound(const ECBase::ECString &key);

// The exe's 0x005066E0 (the string maps' key test, one body for every value type): `!empty() && find != end`.
template <>
__declspec(noinline) StringMap<int, ECBase::ECString>::Map::size_type StringMap<
    int, ECBase::ECString>::Map::_Mybase::count(const ECBase::ECString &key) const
{
    return !empty() && const_cast<_Hash *>(this)->find(key) != end();
}

template <>
stdext::hash_map<ECBase::ECString, int>::size_type stdext::_Hash<stdext::_Hmap_traits<
    ECBase::ECString, int, stdext::hash_compare<ECBase::ECString, std::less<ECBase::ECString> >,
    std::allocator<std::pair<const ECBase::ECString, int> >, false> >::erase(const ECBase::ECString &key);

template <>
inline __declspec(noinline) Equipment *SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup>::Get()
    const throw()
{
    return this->value;
}

extern CRules *g_rules;

extern const unsigned int g_quickbarFieldIds[5];

int GetAbilityType(unsigned int ability, int hint);

static __forceinline void AddFieldInline(Gff4::Template &local, unsigned int id, unsigned int value)
{
    local.AddField(id, Gff4::FieldType(value));
}

static __forceinline void UnregisterNamedMember(CCCreatureStats *self, const ECBase::ECString &name)
{
    SmartData::IAttribute *table = self;
    table->RemoveMember(table->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

static __forceinline void RegisterNamedMember(SmartData::IAttribute &table, const ECBase::ECString &name, void *attr)
{
    unsigned int crc = Crc32Wide(name.c_str(), name.size());
    table.AddMember(crc, attr);
    table.SetMemberName((void *)&name, crc);
}

static __forceinline CreatureProperty *const *PropPtr(ECBase::ECDynArray<CreatureProperty *> &props, unsigned int index)
{
    if (index < props.InlineSize())
    {
        return &props.CheckedAt(index);
    }
    return &ECBase::ECDynArray<CreatureProperty *>::s_default;
}

static __forceinline float LookupPropBase(CreatureProperties &props, unsigned int index)
{
    if (index < props.InlineSize())
    {
        CreatureProperty *const *e = &props.CheckedAt(index);
        _ReadWriteBarrier();
        if (*e != 0)
        {
            return (*props.GetProperty(index))->GetBase();
        }
    }
    return 0.0f;
}

static __forceinline void StorePropBase(CreatureProperties &props, unsigned int index, float value)
{
    if (index < props.InlineSize())
    {
        CreatureProperty *const *e = &props.CheckedAt(index);
        _ReadWriteBarrier();
        if (*e != 0)
        {
            (*props.GetProperty(index))->SetBase(value);
            return;
        }
    }
    props.dirty = true;
}

static __forceinline void MapFirst(const Map<int, QuickslotEntry *> &bar, Map<int, QuickslotEntry *>::Iterator &cursor)
{
    if (bar.entries.empty())
    {
        cursor.valid = false;
    }
    else
    {
        cursor.it = const_cast<Map<int, QuickslotEntry *>::Tree &>(bar.entries).begin();
        cursor.valid = true;
    }
}

static __forceinline float InlineGetCurrent(CreatureProperties &props, unsigned int id)
{
    if (id < 1000 && id < props.InlineSize() && *PropPtr(props, id))
    {
        return (*props.GetProperty(id))->GetCurrent();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < props.heroicProperties.InlineSize() &&
             *((CreatureProperties *)&props.heroicProperties)->GetProperty(id - 1000))
    {
        return (*((CreatureProperties *)&props.heroicProperties)->GetProperty(id - 1000))->GetCurrent();
    }
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.InlineSize() &&
             *PropPtr(CreatureProperties::s_partyProperties, id - 2000))
    {
        return (*((CreatureProperties *)&CreatureProperties::s_partyProperties)->GetProperty(id - 2000))->GetCurrent();
    }
    return 0.0f;
}

static __forceinline float InlineGetCurrentDirect(CreatureProperties &props, unsigned int id)
{
    if (id < 1000 && id < props.InlineSize() && *PropPtr(props, id))
    {
        return (*PropPtr(props, id))->GetCurrent();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < props.heroicProperties.InlineSize() &&
             *((CreatureProperties *)&props.heroicProperties)->GetProperty(id - 1000))
    {
        return (*((CreatureProperties *)&props.heroicProperties)->GetProperty(id - 1000))->GetCurrent();
    }
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.InlineSize() &&
             *PropPtr(CreatureProperties::s_partyProperties, id - 2000))
    {
        return (*((CreatureProperties *)&CreatureProperties::s_partyProperties)->GetProperty(id - 2000))->GetCurrent();
    }
    return 0.0f;
}

static __forceinline float InlineGetModifier(CreatureProperties &props, unsigned int id)
{
    if (id < 1000 && id < props.InlineSize() && *PropPtr(props, id))
    {
        return (*props.GetProperty(id))->GetModifier();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < props.heroicProperties.InlineSize() &&
             *((CreatureProperties *)&props.heroicProperties)->GetProperty(id - 1000))
    {
        return (*((CreatureProperties *)&props.heroicProperties)->GetProperty(id - 1000))->GetModifier();
    }
    else if (id >= 2000 && id - 2000 < CreatureProperties::s_partyProperties.InlineSize() &&
             *PropPtr(CreatureProperties::s_partyProperties, id - 2000))
    {
        return (*((CreatureProperties *)&CreatureProperties::s_partyProperties)->GetProperty(id - 2000))->GetModifier();
    }
    return 0.0f;
}

static __forceinline float InlineSaveCurrent(CreatureProperties &props, unsigned int i)
{
    return !(i < props.InlineSize()) || !*PropPtr(props, i) ? 0.0f : (*props.GetProperty(i))->GetCurrent();
}

static __forceinline float InlineSaveCurrentDirect(CreatureProperties &props, unsigned int i)
{
    return !(i < props.InlineSize()) || !*PropPtr(props, i) ? 0.0f : (*PropPtr(props, i))->GetCurrent();
}

static __forceinline C2DASource *FindAbilityTable(GdaStore *s)
{
    return s->FindTable(1);
}

static __forceinline void AdvanceQuickbarCursor(CCCreatureStats *stats, Map<int, QuickslotEntry *> *e)
{
    unsigned int last = (unsigned int)e->entries.size() - 1;
    _ReadWriteBarrier();
    if ((unsigned int)stats->quickbarCursor >= last)
    {
        stats->PublishQuickslotReasons();
        stats->quickbarCursor = 0;
    }
    else
    {
        stats->quickbarCursor = stats->quickbarCursor + 1;
    }
}

// Save schema templates destroy the field array inline and call the vector
// cleanup out of line.

extern const double DAT_00ADE210;

static __forceinline void AddSaveField(Gff4::Template *saveTemplate, unsigned int id)
{
    saveTemplate->AddField(id, Gff4::FieldType(0xa000ffff));
}

// The out-of-line element accessor (ECDynArray<CreatureProperty*>::At
// 0x00642E20), dereferenced.
static __forceinline CreatureProperty *PropertyAt(ECBase::ECDynArray<CreatureProperty *> &properties,
                                                  unsigned int index)
{
    return *static_cast<CreatureProperty **>(properties.At(index));
}

extern AppearanceCache g_appearanceCache;

// Out of line in the exe (the folded getter 0x0053CC40); its body is visible to
// the unit, so the ability id stays in edi across the calls.
template <>
inline __declspec(noinline) CCCreatureStats *SmartData::Attribute<CCCreatureStats *,
                                                                  SmartData::PointerMemberLookup>::Get() const throw()
{
    return this->value;
}

extern const int DAT_00B5940C;

template __declspec(noinline) CScriptEvent::ResourceName *ECBase::ECDynArray<CScriptEvent::ResourceName>::GetOrDefault(
    unsigned int);

template __declspec(noinline) void std::vector<CScriptEvent::ResourceName>::resize(size_type);

typedef std::list<CooldownEntry *>::iterator EntryIterator;

typedef ECBase::ECList<CooldownEntry *>::Cursor ListCursor;

template __declspec(noinline) void std::list<CooldownEntry *>::push_back(CooldownEntry *const &value);

// The executable calls these out of line, but VC8 needs their bodies visible to
// track cursor and value aliases.
template <>
inline __declspec(noinline) std::pair<std::list<CooldownEntry *>::iterator, bool>::pair() : first(), second()
{
}

template <>
inline __declspec(noinline) EntryIterator std::find(EntryIterator first, EntryIterator last,
                                                    CooldownEntry *const &value)
{
    _ASSIGN_FROM_BASE(first, std::_Find(_CHECKED_BASE(first), _CHECKED_BASE(last), value));
    return first;
}

template <> inline __declspec(noinline) bool ECBase::ECList<CooldownEntry *>::Contains(void *value)
{
    if (this->empty())
    {
        return false;
    }
    return std::find(this->begin(), this->end(), *static_cast<CooldownEntry *const *>(value)) != this->end();
}

template <> inline __declspec(noinline) CooldownEntry **ECBase::ECList<CooldownEntry *>::GetFirst(Cursor *cursor)
{
    if (this->empty())
    {
        cursor->second = false;
        return &this->defaultValue;
    }
    cursor->first = this->begin();
    cursor->second = true;
    return &*cursor->first;
}

template <> inline __declspec(noinline) ListCursor ECBase::ECList<CooldownEntry *>::erase(Cursor *position)
{
    Cursor result;
    if (position->second)
    {
        position->second = false;
        result.first = std::list<CooldownEntry *>::erase(position->first);
        if (result.first != this->end())
        {
            result.second = true;
        }
    }
    return result;
}

static __forceinline CooldownEntry *&Current(Core::ListQueue<CooldownEntry *> &list, ListCursor &pos)
{
    if (pos.second)
    {
        return *pos.first;
    }
    return list.defaultValue;
}

static __forceinline void AssignCursor(ListCursor &dst, const ListCursor &src)
{
    dst.first = src.first;
    dst.second = src.second;
}

// FUNCTION: 0x00719990
int GetAbilityType(unsigned int ability, int hint)
{
    int value = hint;
    if (value == 0)
    {
        if (!g_rules->GetInt(1, ability, 0xe1a8f4ea, &value))
        {
            value = 0;
        }
    }
    return value;
}

// FUNCTION: 0x007199D0
void *CCCreatureStats::GetAbilityVector(int abilityType)
{
    unsigned idx = abilityType - 1;
    if (idx < 4)
    {
        return (char *)this + (idx + 0x15) * 16;
    }
    return &talents;
}

// FUNCTION: 0x007199F0
void *CCCreatureStats::GetAbilityList(int abilityType)
{
    return GetAbilityVector(abilityType);
}

// FUNCTION: 0x00719A00
void CCCreatureStats::NotifyPropertyChanged(int property, float oldValue, int flag)
{
    CCCreature *c = creature;
    if (c != 0)
    {
        switch (property)
        {
        case 7:
            c->OnHealthChanged(oldValue, *(bool *)&flag);
            break;
        case 8:
            c->OnManaStaminaChanged(oldValue);
            break;
        }
    }
}

// FUNCTION: 0x00719A40
void CCCreatureStats::SetAbilityGuiAttribute(int ability, int value)
{
    CreatureAbilities *abilities = creatureAbilities;
    if (abilities)
    {
        AbilityInstance *inst = (AbilityInstance *)abilities->FindInstance(ability, 0);
        if (inst)
        {
            inst->status.Set(value);
        }
    }
}

// FUNCTION: 0x00719A70
void *CCCreatureStats::GetAbilityGuiInfo(int ability, int flag)
{
    if (creatureAbilities != 0)
    {
        return creatureAbilities->FindInstance(ability, (void *)flag);
    }
    return 0;
}

// FUNCTION: 0x00719A90
void CCCreatureStats::FindAbilityChains(int a, int b)
{
    AbilityChains::Find(this, a, b);
}

// FUNCTION: 0x00719AB0
void CCCreatureStats::RebuildQuickbar()
{
    if (creatureAbilities != 0)
    {
        creatureAbilities->RebuildMovieQuickSlots();
    }
}

// FUNCTION: 0x00719AC0
void CCCreatureStats::SetQuickbarLocked(unsigned char locked)
{
    if (creatureAbilities)
    {
        creatureAbilities->quickbarLocked.Set(*(bool *)&locked);
    }
}

// FUNCTION: 0x00719AE0
void CCCreatureStats::SetQuickslotBar(int bar)
{
    if (creatureAbilities != 0 && bar != creatureAbilities->activeQuickbar && bar < 5)
    {
        creatureAbilities->activeQuickbar = bar;
        creatureAbilities->quickslotsDirty = true;
    }
}

// FUNCTION: 0x00719B10
void CCCreatureStats::ForScript_SetAutoLevelUp(int value)
{
    if (creatureAbilities != 0)
    {
        creatureAbilities->autoLevelUp.Set(value);
    }
}

// FUNCTION: 0x00719B30
void CCCreatureStats::GuiAbilitiesAddIfNotOwner(unsigned int arg, void *creature)
{
    if (this->creature != creature)
    {
        CreatureAbilities *abilities = this->creatureAbilities;
        if (abilities != 0)
        {
            abilities->AddInstancesToStats(arg, creature);
        }
    }
}

// FUNCTION: 0x00719B50
void CCCreatureStats::GuiAbilitiesRemoveIfOwner(int arg, void *creature)
{
    if (this->creature == creature)
    {
        CreatureAbilities *abilities = creatureAbilities;
        if (abilities != 0)
        {
            abilities->RemoveInstancesFromStats(arg, creature);
        }
    }
}

// FUNCTION: 0x00719B70
void CCCreatureStats::UnregisterAttributes()
{
    if (creatureAbilities != 0)
    {
        UnregisterNamedMember(this, L"QuickSlots");
        UnregisterNamedMember(this, L"QuickbarExpandValue");
        UnregisterNamedMember(this, L"QuickbarLocked");
        UnregisterNamedMember(this, L"AutoLevelUp");
        UnregisterNamedMember(this, L"PromptAutoLevelUp");
        UnregisterNamedMember(this, L"Spells");
        UnregisterNamedMember(this, L"Talents");
        UnregisterNamedMember(this, L"Skills");
        UnregisterNamedMember(this, L"ItemAbilities");
        UnregisterNamedMember(this, L"TalentChains");
        UnregisterNamedMember(this, L"SpellChains");
        UnregisterNamedMember(this, L"SkillChains");
        CreatureAbilities *a = creatureAbilities;
        if (a != 0)
        {
            delete a;
        }
        creatureAbilities = 0;
        properties.DeleteHeroicStatList();
    }
}

// FUNCTION: 0x00719EA0
int CCCreatureStats::GetRacialType()
{
    return race.Get();
}

// FUNCTION: 0x00719EB0
void CCCreatureStats::SetRacialType(int race)
{
    this->race.Set(race);
    C2DASource *table = g_rules->gdaStore->FindTable(5);
    if (table != 0)
    {
        int nameId;
        if (table->GetIntByRowId(race, 0xb22d0123, &nameId))
        {
            LocString *p = (LocString *)raceName.GetValueAddress();
            p->stringId = nameId;
            raceName.NotifyObservers();
        }
        else
        {
            ((LocString *)raceName.GetValueAddress())->AssignText(L"Failed race name lookup!");
            raceName.NotifyObservers();
        }
    }
}

// FUNCTION: 0x00719F90
ECBase::ECString CCCreatureStats::GetClassName()
{
    return *((LocString *)className.GetValueAddress())->GetText();
}

// FUNCTION: 0x00719FC0
void CCCreatureStats::SetClassName(int classId)
{
    unsigned int id = 0;
    if (g_rules->GetInt(3, classId, 0x3273f70d, (int *)&id) == true)
        className.Set(LocString(id));
}

// FUNCTION: 0x0071A060
bool CCCreatureStats::ClassHasMana()
{
    return classHasMana.Get();
}

// FUNCTION: 0x0071A070
void CCCreatureStats::SetClassHasMana(int param_1)
{
    C2DASource *table = g_rules->gdaStore->FindTable(3);
    if (table != 0)
    {
        unsigned int local = 0;
        table->GetIntByRowId(param_1, 0x34e302cf, (int *)&local);
        classHasMana.Set(local != 0);
    }
}

// FUNCTION: 0x0071A0C0
unsigned int CCCreatureStats::GetWeaponStyleCondition()
{
    int mainType = 0;
    int offType = 0;
    unsigned int condition = 0xff;

    if (creature != 0)
    {
        void *mainHandId = (void *)0xffffffff;
        void *offHandId = (void *)0xffffffff;
        creature->GetHandItems(&mainHandId, &offHandId);

        CCItem *mainHand = g_clientExoApp->GetItemById((unsigned int)mainHandId);
        CCItem *offHand = g_clientExoApp->GetItemById((unsigned int)offHandId);
        if (mainHand != 0)
        {
            mainType = mainHand->GetBaseItemType();
        }
        if (offHand != 0)
        {
            offType = offHand->GetBaseItemType();
        }

        if (mainType == 6 || mainType == 5)
        {
            condition = 0x10;
        }
        else if (mainType == 2 && offType == 0)
        {
            condition = mainHand->IsTwoHanded() ? 4 : 1;
        }
        else if (mainType == 2 && offType == 3)
        {
            condition = 2;
        }
        else if (mainType == 2 && offType == 2)
        {
            condition = 8;
        }
        else
        {
            condition = 0xff;
        }
    }
    return condition;
}

// FUNCTION: 0x0071A1A0
unsigned int CCCreatureStats::IsModeOn(int ability)
{
    if (creatureAbilities != 0)
    {
        AbilityInstance *inst = (AbilityInstance *)creatureAbilities->FindInstance(ability, 0);
        if (inst != 0)
        {
            return inst->status.Get();
        }
    }
    return 0xffffffff;
}

// FUNCTION: 0x0071A1D0
unsigned char CCCreatureStats::IsQuickbarLocked()
{
    unsigned char r = 0;
    if (creatureAbilities != 0)
    {
        r = creatureAbilities->quickbarLocked.Get();
    }
    return r;
}

// FUNCTION: 0x0071A1F0
unsigned int CCCreatureStats::GetAutoLevelUp()
{
    if (creatureAbilities != 0)
    {
        return creatureAbilities->autoLevelUp.Get();
    }
    return 0;
}

// From src/Game/0x0071A210_CCCreatureAppearance_GetRestrictionGroup.cpp
// FUNCTION: 0x0071A210
unsigned int CCCreatureAppearance::GetRestrictionGroup()
{
    void *entry = g_appearanceCache.GetEntry(restrictionKey);
    return static_cast<AppearanceCache::AppearanceEntry *>(entry)->i9C.v;
}

// FUNCTION: 0x0071A230
float CCCreature::GetAttributeBase(unsigned int index)
{
    ECBase::ECDynArray<CCreatureAttribute *> *list = attributes.GetValueAddress();
    return (*list)[index]->base.Get();
}

// FUNCTION: 0x0071A2F0
int CCCreatureStats::CountAbilities(unsigned int type, int guiType)
{
    int count = 0;
    if (type == 0)
    {
        for (unsigned int k = 0; k < 4; ++k)
        {
            AbilityList &list = talents[k];
            if (guiType == 0)
            {
                count += list.InlineSize();
            }
            else
            {
                for (unsigned int i = 0; i < list.size(); ++i)
                {
                    Ability *record = GuiAbilityRecords::Find(list[i]);
                    if (record && record->type.Get() == guiType)
                        ++count;
                }
            }
        }
        return count;
    }

    if (guiType == 0)
    {
        AbilityList *list = (AbilityList *)GetAbilityList(type);
        return list->InlineSize();
    }

    AbilityList &list = *(AbilityList *)GetAbilityList(type);
    for (unsigned int i = 0; i < list.size(); ++i)
    {
        Ability *record = GuiAbilityRecords::Find(list[i]);
        if (record && record->type.Get() == guiType)
            ++count;
    }
    return count;
}

// FUNCTION: 0x0071A450
void CCCreatureStats::QueueAbilityAcquiredEvent(int ability, int a2, int a3)
{
    CScriptEvent *ev = 0;
    int type = GetAbilityType(ability, 0);
    if (type == 4)
    {
        unsigned int obj = creature->CGameObject_data.Get();
        ev = new CScriptEvent();
        ev->type = 0x49;
        ev->creator = obj;
        ev->SetObject(0, obj);
        reinterpret_cast<Abilities *>(creature)->SetItemObjectForAbility(ev, ability, a3, 1);
        ev->SetInteger(0, a2);
        ev->SetInteger(1, ability);
        g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, (int)obj, (int)obj, 10, ev);
    }
}

// FUNCTION: 0x0071A530
unsigned char CCCreatureStats::HasActiveBlendTreeAbility()
{
    ECBase::ECString s;
    for (unsigned int i = 0; i < activeModalAbilities.InlineSize(); ++i)
    {
        g_rules->GetString(1, activeModalAbilities[i], 0x70f463fa, &s);
        if (s.size() > 0)
        {
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x0071A620
void CreatureProperties::SetModifier(unsigned int id, float value)
{
    if (id < 1000 && id < InlineSize() && (*this)[id])
    {
        PropertyAt(*this, id)->SetModifier(value);
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.InlineSize() &&
             PropertyAt(heroicProperties, id - 1000))
    {
        PropertyAt(heroicProperties, id - 1000)->SetModifier(value);
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.InlineSize() && s_partyProperties[id - 2000])
    {
        PropertyAt(s_partyProperties, id - 2000)->SetModifier(value);
    }
    dirty = true;
}

// FUNCTION: 0x0071A710
void CreatureProperties::AddCurrent(unsigned int id, float value)
{
    if (id < 1000 && id < InlineSize() && (*this)[id])
    {
        PropertyAt(*this, id)->AddCurrent(value);
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.InlineSize() &&
             PropertyAt(heroicProperties, id - 1000))
    {
        PropertyAt(heroicProperties, id - 1000)->AddCurrent(value);
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.InlineSize() && s_partyProperties[id - 2000])
    {
        PropertyAt(s_partyProperties, id - 2000)->AddCurrent(value);
    }
    dirty = true;
}

// FUNCTION: 0x0071A800
void CreatureProperties::AddModifier(unsigned int id, float value)
{
    if (id < 1000 && id < InlineSize() && (*this)[id])
    {
        PropertyAt(*this, id)->AddModifier(value);
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.InlineSize() &&
             PropertyAt(heroicProperties, id - 1000))
    {
        PropertyAt(heroicProperties, id - 1000)->AddModifier(value);
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.InlineSize() && s_partyProperties[id - 2000])
    {
        PropertyAt(s_partyProperties, id - 2000)->AddModifier(value);
    }
    dirty = true;
}

// From src/Game/0x0071A8F0_CooldownEntry_CooldownEntry.cpp
// FUNCTION: 0x0071A8F0
CooldownEntry::CooldownEntry(int id, ECBase::ECString *tag, float duration)
    : abilityId(id), tag(*tag), duration(duration), timeLeft(0.0f), fractionLeft(0.0f)
{
}

// FUNCTION: 0x0071A940
void CCCreatureStats::RegisterAttributes()
{
    AddNamedMember(L"ClassHasMana", &classHasMana);
    AddNamedMember(L"ClassName", &className);
    AddNamedMember(L"RaceName", &raceName);
    AddNamedMember(L"Race", &race);
}

// FUNCTION: 0x0071AB10
void CCCreatureStats::RegisterCreatureAbilitiesAttributes()
{
    if (creatureAbilities != 0)
    {
        RegisterNamedMember(*this, L"QuickSlots", &creatureAbilities->quickSlots);
        RegisterNamedMember(*this, L"QuickbarLocked", &creatureAbilities->quickbarLocked);
        RegisterNamedMember(*this, L"AutoLevelUp", &creatureAbilities->autoLevelUp);
        RegisterNamedMember(*this, L"Spells", &creatureAbilities->spells);
        RegisterNamedMember(*this, L"Talents", &creatureAbilities->talents);
        RegisterNamedMember(*this, L"Skills", &creatureAbilities->skills);
        RegisterNamedMember(*this, L"ItemAbilities", &creatureAbilities->itemAbilities);
        RegisterNamedMember(*this, L"TalentChains", &creatureAbilities->talentChains);
        RegisterNamedMember(*this, L"SpellChains", &creatureAbilities->spellChains);
        RegisterNamedMember(*this, L"SkillChains", &creatureAbilities->skillChains);
    }
}

// FUNCTION: 0x0071AFB0
int CCCreatureStats::GetBackground()
{
    return (int)LookupPropBase(properties, 0x25);
}

// FUNCTION: 0x0071B010
int CCCreatureStats::GetClass()
{
    return (int)LookupPropBase(properties, 0x1b);
}

// FUNCTION: 0x0071B070
void CCCreatureStats::SetClass(int classId)
{
    float value;
    (volatile float &)value = (float)classId;
    StorePropBase(properties, 0x1b, value);
    SetClassName(classId);
    SetClassHasMana(classId);
}

// FUNCTION: 0x0071B0E0
void CCCreatureStats::UpdateRegeneration(int delta, bool flag)
{
    regenerationAccumulatorMs += delta;
    int threshold;
    int rflag;
    if (flag)
    {
        threshold = 2000;
        rflag = 1;
    }
    else
    {
        threshold = 3000;
        rflag = 0;
    }
    CreatureProperties *props = &properties;
    float v7 = InlineGetCurrent(*props, 7);
    float v8 = InlineGetCurrent(*props, 8);
    while (regenerationAccumulatorMs > threshold)
    {
        regenerationAccumulatorMs -= threshold;
        if (InlineGetCurrentDirect(*props, 7) > 0.0f)
        {
            props->RegenerateAll(rflag);
            properties.dirty = true;
        }
    }
    NotifyPropertyChanged(7, v7, 1);
    NotifyPropertyChanged(8, v8, 1);
}

// FUNCTION: 0x0071B230
void CCCreatureStats::SetBase(unsigned int id, float value, int flag)
{
    float old = properties.GetCurrent(id);
    properties.SetBase(id, value);
    NotifyPropertyChanged(id, old, flag);
}

// FUNCTION: 0x0071B280
void CCCreatureStats::SetModifier(unsigned int id, float value, int flag)
{
    float old = properties.GetCurrent(id);
    properties.SetModifier(id, value);
    NotifyPropertyChanged(id, old, flag);
}

// FUNCTION: 0x0071B2D0
void CCCreatureStats::AddModifier(unsigned int id, float value, int a3)
{
    float old = properties.GetCurrent(id);
    properties.AddModifier(id, value);
    NotifyPropertyChanged(id, old, a3);
}

// FUNCTION: 0x0071B320
void CCCreatureStats::SetCurrent(unsigned int id, float value, int flag)
{
    float old = properties.GetCurrent(id);
    properties.SetCurrent(id, value);
    NotifyPropertyChanged(id, old, flag);
}

// FUNCTION: 0x0071B370
void CCCreatureStats::AddToCurrent(int property, float value, int flag)
{
    float oldValue = properties.GetCurrent(property);
    properties.AddCurrent(property, value);
    NotifyPropertyChanged(property, oldValue, flag);
}

// FUNCTION: 0x0071B3C0
void CCCreatureStats::ApplyItemStats(CCItem *item, float scale)
{
    C2DASource *itemStats = g_rules->gdaStore->FindTable(0x6e);
    C2DASource *propertyTable = g_rules->gdaStore->FindTable(0x6d);
    C2DASource *baseItems = g_rules->gdaStore->FindTable(0x59);
    C2DASource *materialScaling = g_rules->gdaStore->FindTable(0x9f);
    if (!itemStats || !baseItems || !propertyTable || !materialScaling)
        return;

    const int rowCount = propertyTable->vf14();
    int materialRow = 0;
    const int materialType = item->materialType.Get();
    baseItems->GetIntByRowId(materialType, 0x56bce3d9, &materialRow);
    int row;
    // VC8 folds these equivalent row guards after allocating the loop index.
    if (itemStats != baseItems)
    {
        row = 0;
        if (rowCount <= row)
            return;
    }
    else
    {
        row = 0;
        if (rowCount <= row)
            return;
    }
    do
    {
        int propertyId = 0;
        propertyTable->GetIntByRowIndex(row, 0xd6505aa1, &propertyId);
        if (!propertyId)
            continue;

        ECBase::ECString columnName;
        propertyTable->GetStringByRowIndex(row, 0xb49ca166, &columnName);
        const unsigned int columnHash = columnName.ToLowerAscii().Crc32();

        float baseValue = 0.0f;
        const unsigned short baseItem = item->GetBaseItem();
        itemStats->GetFloatByRowId(baseItem, columnHash, &baseValue);
        float multiplier = 1.0f;
        materialScaling->GetFloatByRowId(materialRow, columnHash, &multiplier);
        if (multiplier <= 0.0f)
            multiplier = 1.0f;

        const float itemValue = multiplier * baseValue;
        const float modifier = itemValue * scale;
        AddModifier(propertyId, modifier, 1);
    } while (++row < rowCount);
}

// FUNCTION: 0x0071B600
void CCCreatureStats::ApplyPassive(unsigned int ability, int condition, bool apply)
{
    int passiveRow = 0;
    g_rules->GetInt(1, ability, 0xC4EE8EE0, &passiveRow);
    if (passiveRow == 0)
        return;

    ability = passiveRow;
    const unsigned int &row = ability;
    GdaStore *store = g_rules->gdaStore;
    C2DASource *table = store->FindTable(0x75);
    if (table == 0)
    {
        return;
    }

    int conditionMask = 0;
    g_rules->GetInt(0x75, row, 0xCA5FBBE9, &conditionMask);
    float factor = 0.0f;
    if (conditionMask == 0)
    {
        factor = 1.0f;
    }
    else
    {
        switch (condition)
        {
        case 0x10:
            if (conditionMask & 0x10)
                factor = 1.0f;
            break;
        case 1:
            if (conditionMask & 1)
                factor = 1.0f;
            break;
        case 2:
            if (conditionMask & 2)
                factor = 1.0f;
            break;
        case 4:
            if (conditionMask & 4)
                factor = 1.0f;
            break;
        case 8:
            if (conditionMask & 8)
                factor = 1.0f;
            break;
        }
    }
    if (!apply)
    {
        factor *= -1.0f;
    }

    for (int i = 1; i <= 3; i++)
    {
        ECBase::ECString propertyName;
        ECBase::ECString modifierName;
        ECBase::ECString::Format(&propertyName, L"Prop%d", i);
        ECBase::ECString::Format(&modifierName, L"Modifier%d", i);
        unsigned int propertyColumn = propertyName.ToLowerAscii().Crc32();
        unsigned int modifierColumn = modifierName.ToLowerAscii().Crc32();

        int propertyId = 0;
        table->GetIntByRowId(row, propertyColumn, &propertyId);
        if (propertyId == 0)
        {
            break;
        }
        float modifier = 0.0f;
        bool hasModifier = table->GetFloatByRowId(row, modifierColumn, &modifier);
        if (!hasModifier)
        {
            break;
        }

        int previousMaxHealth;
        if (creature != 0)
        {
            previousMaxHealth = creature->GetMaxHealth();
        }
        else
        {
            previousMaxHealth = -1;
        }
        float scaled = modifier * factor;
        AddModifier(propertyId, scaled, 1);
        float current = properties.GetCurrent(propertyId);
        int maxHealth;
        if (creature != 0)
        {
            maxHealth = creature->GetMaxHealth();
        }
        else
        {
            maxHealth = -1;
        }
        if (apply && propertyId == 7 && previousMaxHealth != maxHealth &&
            static_cast<int>(current) == previousMaxHealth)
        {
            float now = properties.GetCurrent(7);
            SetCurrent(propertyId, now + modifier, 0);
        }
    }
}

// FUNCTION: 0x0071B970
void CCCreatureStats::ReapplyPassivesForCondition()
{
    int condition = GetWeaponStyleCondition();
    if (condition != appliedStyleCondition)
    {
        ECBase::ECDynArray<unsigned int> *list = talents;
        int remaining = 4;
        do
        {
            for (unsigned int i = 0; i < list->size(); ++i)
            {
                ApplyPassive((*list)[i], appliedStyleCondition, false);
                ApplyPassive((*list)[i], condition, true);
            }
            ++list;
        } while (--remaining);
        appliedStyleCondition = condition;
    }
}

// FUNCTION: 0x0071BA40
void CCCreatureStats::SaveToStruct(Gff4::BlockRef *builder)
{
    float a = InlineSaveCurrent(properties, 7);
    float b = InlineSaveCurrent(properties, 8);
    ECBase::ECDynArray<unsigned int> *p = talents;
    int n = 4;
    do
    {
        for (unsigned int i = 0; i < p->size(); ++i)
        {
            ApplyPassive((*p)[i], appliedStyleCondition, false);
            ApplyPassive((*p)[i], 255, true);
        }
        ++p;
    } while (--n);
    properties.WriteToSave(builder, creature->charType == 1);
    for (unsigned int j = 0; j < 4; ++j)
    {
        if (s_abilityListEnabled[j])
        {
            Gff4::BlockRef ref;
            builder->GetStructFieldRef(&ref, s_abilityListFieldIds[j]);
            ECBase::ECDynArray<unsigned int> *list = &talents[j];
            if (ref.block)
            {
                ref.ResizeList(list->InlineSize());
                for (unsigned int i = 0; i < list->size(); ++i)
                {
                    ref.SetListElementDword(i, (int *)&(*list)[i]);
                }
            }
        }
    }
    if (builder->HasField(0x4054))
    {
        Gff4::BlockRef ref;
        builder->GetStructFieldRef(&ref, 0x4054);
        if (ref.block)
        {
            unsigned int count = activeModalAbilities.InlineSize();
            ref.ResizeList(count);
            for (unsigned int i = 0; i < count; ++i)
            {
                ref.SetListElementDword(i, (int *)&activeModalAbilities[i]);
            }
        }
    }
    if (creature && creatureAbilities)
    {
        creatureAbilities->SaveQuickbars(builder);
    }
    p = talents;
    n = 4;
    do
    {
        for (unsigned int i = 0; i < p->size(); ++i)
        {
            ApplyPassive((*p)[i], 255, false);
            ApplyPassive((*p)[i], appliedStyleCondition, true);
        }
        ++p;
    } while (--n);
    if (a != InlineSaveCurrentDirect(properties, 7))
        SetCurrent(7, a, 1);
    if (b != InlineSaveCurrentDirect(properties, 8))
        SetCurrent(8, b, 1);
}

bool IsLogSuppressed();

// FUNCTION: 0x0071BE90
int CCCreatureStats::ForScript_GetBackgroundDefaultsIndex()
{
    int racial = GetRacialType() * 10;
    int cls = GetClass();
    int total = (cls + racial) * 100;
    return GetBackground() + total;
}

// FUNCTION: 0x0071BEC0
bool CCCreatureStats::HasAbility(unsigned int ability, int abilityType)
{
    int t = GetAbilityType(ability, abilityType);
    ECBase::ECDynArray<unsigned int> *v = (ECBase::ECDynArray<unsigned int> *)GetAbilityVector(t);
    return v->VectorContains(ability);
}

// FUNCTION: 0x0071BEF0
bool CCCreatureStats::IsAbilityAvailable(unsigned int ability)
{
    Ability *rec = GuiAbilityRecords::Find(ability);
    if (rec != 0)
    {
        int level = creature->GetLevel();
        bool levelOk = level >= rec->m178.Get();
        bool bVar1 = rec->m168.Get() == 0 || HasAbility(rec->m168.Get(), 0);
        bool bVar2 =
            rec->m188.Get() == 0 || (double)creature->GetAttributeBase(rec->m188.Get()) >= (double)rec->m198.Get();
        bool bVar3 = true;
        if (GetAbilityType(ability, 0) == 1)
        {
            C2DASource *t = FindAbilityTable(g_rules->gdaStore);
            int id = 0;
            t->GetIntByRowId(ability, 0xde32796d, &id);
            t = g_rules->gdaStore->FindTable(0x6f);
            unsigned char flag = 0;
            t->GetBoolByRowId(id, 0x9c01305e, &flag);
            if (flag != 0)
            {
                int iVar7 = 0;
                int i = 0;
                do
                {
                    if (HasAbility(0x18707 - i, 0))
                    {
                        iVar7 = 4 - i;
                        break;
                    }
                    i = i + 1;
                } while (i < 4);
                bVar3 = rec->m1F8.Get() <= iVar7;
            }
        }
        return levelOk && bVar1 && bVar2 && bVar3;
    }
    return false;
}

// FUNCTION: 0x0071C0A0
bool CCCreatureStats::HasAbilitySource(int ability, void *a2, int a3)
{
    if (creatureAbilities != 0)
    {
        return creatureAbilities->HasItemAbilitySource(ability, a2, a3);
    }
    return HasAbility(ability, 0);
}

// FUNCTION: 0x0071C250
CooldownEntry *CooldownManager::Find(int ability, ECBase::ECString *tag)
{
    ListCursor pos;
    CooldownEntry *entry = *known.GetFirst(&pos);
    while (pos.second == true)
    {
        if (entry != 0 && entry->abilityId == ability && tag->EqualsNoCase(entry->tag))
        {
            return entry;
        }
        entry = *known.GetNext_0xC(&pos);
    }
    entry = *running.GetFirst(&pos);
    while (true)
    {
        if (pos.second != true)
        {
            return 0;
        }
        if (entry != 0 && entry->abilityId == ability && tag->EqualsNoCase(entry->tag))
        {
            return entry;
        }
        entry = *running.GetNext_0xC(&pos);
    }
}

// FUNCTION: 0x0071C310
int CCCreatureStats::ForScript_CanUseConditionedAbility(unsigned int ability, int mask, int *reason)
{
    int conditions = 0;
    if (!g_rules || !creature)
    {
        return 1;
    }
    g_rules->GetInt(1, ability, 0xb1caee1d, &conditions);
    conditions &= mask;
    int result = 1;
    if (!conditions)
    {
        return 1;
    }
    // Equipment conditions are checked in order. A later weapon style can override an earlier result.
    if (conditions & 0xc7)
    {
        bool valid = true;
        Equipment *equipment = creature->equipment.Get();
        if (equipment)
        {
            CCItem *mainHand = equipment->slots.ItemIn(0);
            CCItem *offHand = equipment->slots.ItemIn(1);
            int mainType = 0;
            int offType = 0;
            if (mainHand)
            {
                mainType = mainHand->GetBaseItemType();
            }
            if (offHand)
            {
                offType = offHand->GetBaseItemType();
            }
            if (conditions & 4)
            {
                valid = mainType == 6;
                if (reason && !valid)
                {
                    *reason = 0x364d9;
                    return 0;
                }
            }
            else
            {
                if (conditions & 1)
                {
                    valid = mainType == 2 || offType == 2 || mainType == 0;
                    if (reason && !valid)
                    {
                        *reason = 0x364da;
                    }
                }
                if (conditions & 2)
                {
                    valid = offType == 3;
                    if (reason && !valid)
                    {
                        *reason = 0x364db;
                    }
                }
                if (conditions & 0x40)
                {
                    if (offType == 2 && mainType == 2)
                    {
                        valid = true;
                    }
                    else
                    {
                        valid = false;
                        if (reason)
                        {
                            *reason = 0x4d082;
                        }
                    }
                }
                if (conditions & 0x80)
                {
                    valid = mainType == 2 && mainHand->IsTwoHanded();
                    if (!valid && reason)
                    {
                        *reason = 0x5c674;
                    }
                }
            }
        }
        if (!valid)
        {
            return 0;
        }
    }

    if (conditions & 0x100)
    {
        int restriction = 0;
        g_rules->GetInt(1, ability, 0xc7e5bb24, &restriction);
        unsigned int group = 0;
        if (creature && creature->appearance)
        {
            group = reinterpret_cast<CCCreatureAppearance *>(creature->appearance)->GetRestrictionGroup();
        }
        if (!(restriction & group))
        {
            if (reason)
            {
                *reason = 0x5d8be;
            }
            return 0;
        }
    }

    if (conditions & 0xe00)
    {
        if (GetClass() == 1 && !(conditions & 0x800))
        {
            if (reason)
            {
                *reason = 0x5d8bf;
            }
            return 0;
        }
        else if (GetClass() == 2 && !(conditions & 0x200))
        {
            if (reason)
            {
                *reason = 0x5d8c0;
            }
            return 0;
        }
        else if (GetClass() == 3 && !(conditions & 0x400))
        {
            if (reason)
            {
                *reason = 0x5d8c1;
            }
            return 0;
        }
    }

    if (conditions & 0x10)
    {
        int modal = 0;
        if (g_rules->GetInt(1, ability, 0x07342ea2, &modal) && modal && !HasActiveModalAbility(modal))
        {
            if (reason)
            {
                *reason = 0x4be85;
            }
            result = 0;
        }
    }
    return result;
}

// FUNCTION: 0x0071C620
int CCCreatureStats::ForScript_GetQuickslot(int key)
{
    CreatureAbilities *abilities = creatureAbilities;
    if (abilities != 0)
    {
        int index = abilities->activeQuickbar;
        Map<int, QuickslotEntry *> *slots = &abilities->quickbars[index];
        QuickslotEntry *entry = slots->FindValue(key);
        if (entry != 0)
            return entry->abilityId;
    }
    return 0;
}

// FUNCTION: 0x0071C660
CooldownManager::CooldownManager(CCCreatureStats *s) : known(0), running(0), stats(s)
{
}

// FUNCTION: 0x0071C6C0
CooldownManager::~CooldownManager()
{
    ListCursor pos;
    CooldownEntry *entry = *running.GetFirst(&pos);
    while (pos.second == true)
    {
        if (!known.Contains(&entry))
        {
            AssignCursor(pos, running.erase(&pos));
            delete entry;
            entry = Current(running, pos);
        }
        else
        {
            entry = *running.GetNext_0xC(&pos);
        }
    }
    DestroyEntries();
}

// FUNCTION: 0x0071C7E0
void CooldownManager::Remove(int ability, ECBase::ECString *tag)
{
    CooldownEntry *entry = Find(ability, tag);
    CooldownEntry *removed = entry;
    known.ListRemoveValue(&removed);
    bool inRunning = running.Contains(&removed);
    if (!inRunning)
    {
        delete entry;
    }
}

// FUNCTION: 0x0071C840
void CooldownManager::Tick(float dt)
{
    ListCursor pos;
    CooldownEntry *__restrict current = *running.GetFirst(&pos);
    bool more = pos.second;
    CooldownEntry *entry = current;
    while (more == true)
    {
        float remaining = current->timeLeft.Get();
        remaining = remaining - dt > 0.0f ? remaining - dt : 0.0f;
        current->timeLeft.Set(remaining);
        if (current->duration > 0.0f)
        {
            current->fractionLeft.Set(remaining / current->duration);
        }
        else
        {
            current->fractionLeft.Set(0.0f);
        }
        CooldownEntry **next;
        if (remaining > 0.0f)
        {
            next = running.GetNext_0xC(&pos);
            more = pos.second;
            entry = current = *next;
            continue;
        }
        else
        {
            AssignCursor(pos, running.erase(&pos));
            more = pos.second;
            if (!known.Contains(&entry))
            {
                delete current;
            }
            next = &Current(running, pos);
        }
        current = *next;
        entry = current;
    }
}

// FUNCTION: 0x0071C990
void CCCreatureStats::ReapplyAnimationTrees()
{
    for (StringMap<int, ECBase::ECString>::Cursor cursor = animationTrees.First(); cursor.second;
         animationTrees.Next(cursor))
    {
        const ECBase::ECString &name = cursor.second ? cursor.first->first : animationTrees.name;
        creature->ApplyAnimationTree(0, const_cast<ECBase::ECString *>(&name), false);
    }
}

// FUNCTION: 0x0071CA00
CooldownManager *CCCreatureStats::Cooldowns()
{
    if (cooldowns == 0)
    {
        cooldowns = new CooldownManager(this);
    }
    return cooldowns;
}

// FUNCTION: 0x0071CA70
void CCCreatureStats::TickCooldowns(float dt)
{
    CooldownManager *cm = Cooldowns();
    cm->Tick(dt);
}

#pragma inline_depth(0)
// FUNCTION: 0x0071CCD0
void CCCreatureStats::EnsureCreatureAbilities()
{
    if (creatureAbilities == 0)
    {
        creatureAbilities = new CreatureAbilities();
        RegisterCreatureAbilitiesAttributes();
        unsigned int i = 0;
        ECBase::ECDynArray<unsigned int> *v = talents;
        do
        {
            unsigned int j = 0;
            if (0 < v->size())
            {
                do
                {
                    ECBase::ECString s;
                    const unsigned int &ab = (*v)[j];
                    void *cd = Cooldowns()->Find(ab, &s);
                    const unsigned int &ability = (*v)[j];
                    unsigned int type = i + 1;
                    creatureAbilities->AddOrUpdateInstance(ability, type, 0, cd);
                } while (++j < v->size());
            }
            ++i;
            ++v;
        } while (i < 4);
        properties.LoadHeroicDefinitions(creature->charType == 1);
    }
}
#pragma inline_depth()

// FUNCTION: 0x0071CE60
float CCCreatureStats::ForScript_GetRemainingCooldown(unsigned int a, unsigned int b)
{
    CooldownEntry *found = Cooldowns()->Find(a, reinterpret_cast<ECBase::ECString *>(b));
    if (found != 0)
        return found->timeLeft.Get();
    return 0.0f;
}

// FUNCTION: 0x0071CE90
int CCCreatureStats::CanUseAbility(unsigned int ability, int *out, std::wstring *name)
{
    if (ability == 0)
    {
        goto fail1;
    }
    {
        int type = GetAbilityType(ability, 0);
        ECBase::ECString s;
        if (type == 4)
        {
            if (name != 0)
            {
                s = *(ECBase::ECString *)name;
            }
            if (!HasAbilitySource(ability, &s, -1))
            {
                if (out != 0)
                {
                    *out = 0x3ba76;
                }
                goto fail1;
            }
            else if (creatureAbilities != 0 && !creatureAbilities->CanUseItem(ability, creature, &s))
            {
                if (out != 0)
                {
                    *out = 0;
                }
                goto fail2;
            }
        }
        if (activeModalAbilities.VectorContains(ability))
        {
            return 1;
        }
        unsigned int flags = (4u << type) | 0x80u;
        if ((flags & creature->GetEffectsFlags()) != 0)
        {
            if (out != 0)
            {
                *out = 0x36a90;
            }
            return 0;
        }
        float cost = 0.0f;
        g_rules->GetFloat(1, ability, 0xf03d763e, &cost);
        float modifier = InlineGetModifier(properties, 41);
        float factor = (float)((double)modifier * 0.009999999776482582 + 1.0);
        cost = factor * cost;
        float current = InlineGetCurrent(properties, 8);
        if (current < cost)
        {
            if (!activeModalAbilities.VectorContains(0x29cc))
            {
                if (out != 0)
                {
                    *out = ClassHasMana() ? 0x5bdcb : 0x5bdcc;
                }
                return 0;
            }
        }
        int r = ForScript_CanUseConditionedAbility(ability, 0x7fffffff, out);
        if (!r)
            return 0;
        if (ForScript_GetRemainingCooldown(ability, (unsigned int)&s) > 0.0f)
            return 0;
        {
            Command *cmd = creature->GetCurrentCommand();
            if (cmd == 0 || cmd->type != 0x19 || cmd->data == 0)
            {
                goto ret1;
            }
            if (cmd->data->GetInteger(0) != (int)ability)
            {
                goto ret1;
            }
            unsigned int conj = creature->ForScript_IsConjuring();
            if (conj != 0x25 && conj != 7)
            {
                goto ret1;
            }
            if (out != 0)
            {
                *out = 0x60a03;
            }
        }
        return 0;
    ret1:
        return 1;
    }
fail1:
    _ReadWriteBarrier();
    return 0;
fail2:
    return 0;
}

// FUNCTION: 0x0071D1B0
void CCCreatureStats::RefreshQuickslotUsable(unsigned char all)
{
    Map<int, QuickslotEntry *> &bar = creatureAbilities->quickbars[creatureAbilities->activeQuickbar];
    Map<int, QuickslotEntry *>::Iterator cursor;
    MapFirst(bar, cursor);
    unsigned int index = 0;
    while (cursor.valid)
    {
        if (all || index++ == (unsigned int)quickbarCursor)
        {
            QuickslotEntry *entry = bar.Value(cursor);
            if (entry)
            {
                int reason = -1;
                CanUseAbility(entry->abilityId, &reason, reinterpret_cast<std::wstring *>(&entry->name));
                entry->flag68 = entry->errorReason != reason;
                entry->errorReason = reason;
            }
        }
        bar.Next(cursor);
    }
}

// FUNCTION: 0x0071D2B0
void CCCreatureStats::PublishQuickslotReasons()
{
    Map<int, QuickslotEntry *> &bar = creatureAbilities->quickbars[creatureAbilities->activeQuickbar];
    Map<int, QuickslotEntry *>::Iterator cursor;
    MapFirst(bar, cursor);
    while (cursor.valid)
    {
        QuickslotEntry *entry = bar.Value(cursor);
        if (entry && entry->flag68)
        {
            RefreshQuickslotUsable(1);
            break;
        }
        bar.Next(cursor);
    }
    MapFirst(bar, cursor);
    while (cursor.valid)
    {
        QuickslotEntry *entry = bar.Value(cursor);
        if (entry)
            creatureAbilities->SetInstanceError(entry->abilityId, entry->errorReason, &entry->name);
        bar.Next(cursor);
    }
}

// FUNCTION: 0x0071D4A0
void CCCreatureStats::UpdateQuickbarUsable()
{
    if (creature == 0)
    {
        return;
    }
    if (creatureAbilities == 0)
    {
        return;
    }
    GUI::DragonAgeGUISystem *gui = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
    g_clientExoApp->GetParty();
    int controlled;
    if (g_clientExoApp == 0)
    {
        controlled = -1;
    }
    else
    {
        controlled = g_clientExoApp->GetControlledCreatureId();
    }
    CCCreature *c = creature;
    if ((unsigned int)controlled != c->CGameObject_data.Get())
    {
        if (gui == 0)
        {
            return;
        }
        unsigned int guiId = gui->selectedChar.Get();
        if (guiId != c->CGameObject_data.Get())
        {
            return;
        }
    }
    RefreshQuickslotUsable(0);
    Map<int, QuickslotEntry *> *e = &creatureAbilities->quickbars[creatureAbilities->activeQuickbar];
    _ReadWriteBarrier();
    AdvanceQuickbarCursor(this, e);
}

// FUNCTION: 0x0071D630
void CooldownManager::SetCooldown(int ability, ECBase::ECString *tag, float duration)
{
    CooldownEntry *entry = Find(ability, tag);
    CooldownEntry *value = entry;
    if (entry != 0)
    {
        if (known.Contains(&value))
        {
            if (duration < DAT_00ADE210)
            {
                duration = 0.0f;
            }
            entry->duration = duration;
            entry->timeLeft.Set(duration);
            entry->fractionLeft.Set(1.0f);
            if (!running.Contains(&value))
            {
                running.push_back(value);
            }
        }
    }
}

// FUNCTION: 0x0071D6D0
CooldownEntry *CooldownManager::FindOrCreate(int ability, ECBase::ECString *tag)
{
    CooldownEntry *entry = Find(ability, tag);
    CooldownEntry *value = entry;
    const bool missing = entry == 0;
    if (missing)
    {
        CooldownEntry *__restrict created = new CooldownEntry(ability, tag, 0.0f);
        entry = created;
        value = created;
        created->timeLeft.Set(0.0f);
        created->fractionLeft.Set(0.0f);
    }
    else if (known.Contains(&value))
    {
        return entry;
    }
    known.push_back(value);
    return entry;
}

#pragma inline_depth(1)

// FUNCTION: 0x0071D7B0
CCCreatureStats::~CCCreatureStats()
{
    if (cooldowns != 0)
    {
        delete cooldowns;
        cooldowns = 0;
    }
    if (creatureAbilities != 0)
    {
        delete creatureAbilities;
        creatureAbilities = 0;
    }
}

#pragma inline_depth()

template <> inline __declspec(noinline) void ECBase::ECDynArray<unsigned int>::SwapRemoveAt(unsigned int index)
{
    if (RawFirst() && index < InlineSize())
    {
        unsigned int &last = *(end() - 1);
        *(begin() + index) = last;
        resize(InlineSize() - 1, 0);
    }
}

// FUNCTION: 0x0071D920
bool CCCreatureStats::GetAbilityList(AbilityList *out, unsigned int type, int onlyCooling)
{
    if (type == 4)
        return false;
    if (type != 0)
    {
        if (type - 1 >= 4)
            return false;
        out->append((const AbilityList *)GetAbilityList(type));
    }
    else
    {
        for (unsigned int t = 1; t <= 3; ++t)
            out->append((const AbilityList *)GetAbilityList(t));
    }

    if (onlyCooling)
    {
        for (int i = out->InlineSize() - 1; i >= 0; --i)
        {
            GetAbilityType((*out)[i], 0);
            ECBase::ECString tag;
            unsigned int cooldownAbility = (*out)[i];
            float cooldown = ForScript_GetRemainingCooldown(cooldownAbility, (unsigned int)&tag);
            if (cooldown <= 0.0f)
                out->SwapRemoveAt(i);
        }
    }
    return true;
}

// FUNCTION: 0x0071DA90
void CCCreatureStats::ForScript_Engine_SetModalAbilityGUI(unsigned int id, int status, bool quiet)
{
    if (creature == 0)
    {
        return;
    }
    int x1;
    int x2;
    char allow;
    int value = (int)0x80000000;
    ECBase::ECString text;
    g_rules->GetString(1, id, 0x70f463fa, &text);
    x1 = 1;
    Equipment *equipment = creature->equipment.Get();
    CCItem *item = equipment->slots.ItemIn(0);
    if (item != 0)
    {
        g_rules->GetInt(6, item->GetBaseItem(), 0x74dc804, &x1);
    }
    x2 = 1;
    equipment = creature->equipment.Get();
    item = equipment->slots.ItemIn(1);
    if (item != 0)
    {
        g_rules->GetInt(6, item->GetBaseItem(), 0x74dc804, &x2);
    }
    if (x1 == 1 || ((allow = 0), x2 == 1))
    {
        allow = 1;
    }
    if (status == 0)
    {
        if (activeModalAbilities.VectorContains(*(int *)&id) == 1)
        {
            activeModalAbilities.RemoveValue(*(int *)&id);
            value = 0;
            if (text.size() != 0 && allow == 1)
            {
                CommandParameterBlock cpb;
                cpb.animationId = 0x89;
                cpb.playFlag = 1;
                cpb.animationType = 2;
                cpb.name = text;
                creature->QueuePlayAnimation(&cpb, 1, 1, 0);
            }
        }
    }
    else
    {
        if (!activeModalAbilities.VectorContains(*(int *)&id))
        {
            activeModalAbilities.push_back(*(int *)&id);
            value = 1;
            if (text.size() != 0 && allow == 1)
            {
                CommandParameterBlock cpb;
                cpb.animationId = 0x88;
                cpb.playFlag = 1;
                cpb.animationType = (quiet == 0);
                cpb.name = text;
                creature->QueuePlayAnimation(&cpb, 1, 1, -1);
            }
        }
    }
    SetAbilityGuiAttribute(id, value);
}

// FUNCTION: 0x0071DCE0
void CCCreatureStats::SetCooldown(int ability, float duration, void *tag)
{
    Cooldowns()->SetCooldown(ability, (ECBase::ECString *)tag, duration);
}

// FUNCTION: 0x0071DD10
void CCCreatureStats::ForScript_GetConditionedAbilities(std::vector<unsigned int> *out, int conditions)
{
    for (unsigned int i = 0; i < activeModalAbilities.InlineSize(); ++i)
    {
        int *elem = (i < activeModalAbilities.InlineSize()) ? activeModalAbilities.RawFirst() + i
                                                            : &ECBase::ECDynArray<int>::s_default;
        int r = ForScript_CanUseConditionedAbility(*elem, conditions, 0);
        if (r != 1)
        {
            int *p = (i < activeModalAbilities.InlineSize()) ? activeModalAbilities.RawFirst() + i
                                                             : &ECBase::ECDynArray<int>::s_default;
            out->push_back(*(const unsigned int *)p);
        }
    }
}

// FUNCTION: 0x0071DDE0
void __cdecl CCCreatureStats::SaveSchema_Fields(void *builder, void *file)
{
    CreatureProperties::RegisterSaveStructs(builder, file);
    Gff4::Template *t = (Gff4::Template *)builder;
    t->AddField(0x3fb1, Gff4::FieldType(0x80000004));
    t->AddField(0x3fb2, Gff4::FieldType(0x80000004));
    t->AddField(0x3fb3, Gff4::FieldType(0x80000004));
    t->AddField(0x4054, Gff4::FieldType(0x80000005));
}

// FUNCTION: 0x0071DE50
unsigned int __cdecl CCCreatureStats::SaveSchema(void *builder)
{
    Gff4::Template t(0x31535243);
    CCCreatureStats::SaveSchema_Fields(&t, builder);
    return ((Gff4::RootedFile *)builder)->AddTemplate(&t);
}

// FUNCTION: 0x0071DEE0
void CCCreatureStats::CheckModalAbilities(char autoCancel, unsigned int ability, char shapechange)
{
    CCCreatureStats *volatile owner = this;
    _ReadWriteBarrier();
    int modalGroup = 0;
    if (ability != 0)
    {
        g_rules->GetInt(1, ability, 0xe443acf6, &modalGroup);
    }
    unsigned int shapechangeAbility = 0;
    if (shapechange != 0)
    {
        ECBase::ECDynArray<CGameEffect *> effects(0);
        creature->GetAbilityEffects(&effects);
        for (unsigned int i = 0; i < effects.size(); ++i)
        {
            if (effects[i]->effectType == 0x3ec)
            {
                shapechangeAbility = effects[i]->abilityId;
                break;
            }
        }
    }
    ECBase::ECDynArray<int> *modes = &activeModalAbilities;
    if (modes != 0)
    {
        ability = 0;
        int modeGroup = 0;
        for (unsigned int i = 0; i < modes->size(); ++i)
        {
            unsigned int id = (*modes)[i];
            if (autoCancel != 0)
            {
                g_rules->GetInt(1, id, 0x56625c69, reinterpret_cast<int *>(&ability));
                if ((ability & 1) != 0)
                {
                    owner->creature->SwitchModalAbilityOff(id);
                    continue;
                }
            }
            if (modalGroup != 0)
            {
                g_rules->GetInt(1, id, 0xe443acf6, &modeGroup);
                if (modeGroup == modalGroup)
                {
                    owner->creature->SwitchModalAbilityOff(id);
                    continue;
                }
            }
            if (shapechange != 0 && shapechangeAbility != 0 && id != shapechangeAbility)
            {
                owner->creature->SwitchModalAbilityOff(id);
            }
        }
    }
}

// FUNCTION: 0x0071E0D0
void CCCreatureStats::RemoveQueuedAbilityCommands(int ability)
{
    ECStack<Command *> *q = (ECStack<Command *> *)&this->creature->commandQueue;
    ECStack<Command *>::Cursor it;
    Command **p = q->Top(&it);
    Command *cur = *p;
    ECBase::ECDynArray<unsigned short> ids(0);
    if (it.second)
    {
        int target = ability;
        unsigned char type = 0x19;
        do
        {
            if (cur != 0 && cur->type == type)
            {
                type = cur->type == type ? type : 0x19;
                CDataArrays *d = cur->data;
                if (d->GetInteger(0) == target)
                {
                    ability = cur->sequence;
                    ids.push_back(*(unsigned short *)&ability);
                }
            }
            p = q->GetPrev(&it);
            cur = *p;
        } while (it.second);
    }
    for (unsigned int i = 0; i < ids.InlineSize(); ++i)
    {
        this->creature->ForScript_RemoveCommand(ids[i]);
    }
}

// FUNCTION: 0x0071E1D0
void CCCreatureStats::RefreshQueuedAbilities()
{
    if (creatureAbilities != 0)
    {
        ECBase::ECDynArray<QueuedAbility> list(0);
        CCCreature *c = creature;
        if (c != 0)
        {
            ECStack<Command *> *st = (ECStack<Command *> *)&c->commandQueue;
            ECStack<Command *>::Cursor p;
            Command **node = st->Top(&p);
            Command *cur = *node;
            while (p.second)
            {
                if (cur != 0 && cur->type == 0x19)
                {
                    QueuedAbility q;
                    q.abilityId = cur->data->GetInteger(0);
                    q.itemId = cur->data->GetObject(1);
                    list.push_back(q);
                }
                node = st->GetPrev(&p);
                cur = *node;
            }
            Command *cmd = creature->GetCurrentCommand();
            if (cmd != 0 && cmd->type == 0x19)
            {
                QueuedAbility q;
                q.abilityId = cmd->data->GetInteger(0);
                q.itemId = cmd->data->GetObject(1);
                list.push_back(q);
            }
        }
        creatureAbilities->RefreshReadyFlags(&list);
    }
}

typedef ECBase::ECDynArray<CCreatureAttribute *> AttributeList;

typedef SmartData::Attribute<AttributeList, SmartData::IndexedPointerMemberLookup> ListAttribute;

typedef SmartData::Attribute<float> FloatAttribute;

static __forceinline void AppendAttribute(ListAttribute &list, CCreatureAttribute *attribute)
{
    AttributeList *values = list.GetValueAddress();
    values->push_back(attribute);
}

// FUNCTION: 0x0071E300
void CCCreatureStats::RefreshCreatureAttributes()
{
    bool dirty = properties.dirty;
    _ReadWriteBarrier();
    if (dirty)
    {
        unsigned count = creature->attributes.GetValueAddress()->size();
        for (unsigned i = 0; i < count; ++i)
        {
            if (i == 27)
            {
                CCreatureAttribute *&a = creature->attributes.GetValueAddress()->operator[](i);
                float value = properties.GetTotal(27);
                if (a->total.Get() != (int)value)
                {
                    SetClassName((int)properties.GetTotal(27));
                    SetClassHasMana((int)properties.GetTotal(27));
                }
            }
            if (properties.ForScript_GetCreaturePropertyType(i) == 3)
            {
                {
                    FloatAttribute &attr = creature->attributes.GetValueAddress()->operator[](i)->current;
                    float value = properties.GetCurrent(i);
                    attr.Set(value);
                }
                {
                    FloatAttribute &attr = creature->attributes.GetValueAddress()->operator[](i)->total;
                    float value = properties.GetTotal(i);
                    attr.Set(value);
                }
                {
                    FloatAttribute &attr = creature->attributes.GetValueAddress()->operator[](i)->modifier;
                    float value = properties.GetModifier(i);
                    attr.Set(value);
                }
            }
            else if (properties.ForScript_GetCreaturePropertyType(i) == 1)
            {
                {
                    FloatAttribute &attr = creature->attributes.GetValueAddress()->operator[](i)->base;
                    float value = properties.GetBase(i);
                    attr.Set(value);
                }
                {
                    FloatAttribute &attr = creature->attributes.GetValueAddress()->operator[](i)->total;
                    float value = properties.GetTotal(i);
                    attr.Set(value);
                }
                {
                    FloatAttribute &attr = creature->attributes.GetValueAddress()->operator[](i)->modifier;
                    float value = properties.GetModifier(i);
                    attr.Set(value);
                }
            }
            else
            {
                FloatAttribute &attr = creature->attributes.GetValueAddress()->operator[](i)->total;
                float value = properties.GetTotal(i);
                attr.Set(value);
            }
        }
        if (creatureAbilities)
        {
            unsigned n = properties.heroicProperties.size();
            CCCreature *heroicOwner = creature;
            bool changed = false;
            if (heroicOwner->heroicStats.GetValueAddress()->size() != n)
            {
                heroicOwner->heroicStats.GetValueAddressForChange()->Clear(false);
                creature->heroicStats.GetValueAddress()->ReserveIfAboveSize(n);
                changed = true;
            }
            for (unsigned i = 0; i < n; ++i)
            {
                if (changed == true)
                {
                    AppendAttribute(creature->heroicStats, new CCreatureAttribute);
                }
                {
                    FloatAttribute &attr = creature->heroicStats.GetValueAddress()->operator[](i)->base;
                    float value = properties.GetBase(i + 1000);
                    attr.Set(value);
                }
                {
                    FloatAttribute &attr = creature->heroicStats.GetValueAddress()->operator[](i)->total;
                    float value = properties.GetTotal(i + 1000);
                    attr.Set(value);
                }
            }
            n = CreatureProperties::s_partyProperties.size();
            changed = false;
            CCCreature *partyOwner = creature;
            if (partyOwner->heroicPartyStats.GetValueAddress()->size() != n)
            {
                partyOwner->heroicPartyStats.GetValueAddressForChange()->Clear(false);
                creature->heroicPartyStats.GetValueAddress()->ReserveIfAboveSize(n);
                changed = true;
            }
            for (unsigned i = 0; i < n; ++i)
            {
                if (changed == true)
                {
                    AppendAttribute(creature->heroicPartyStats, new CCreatureAttribute);
                }
                {
                    FloatAttribute &attr = creature->heroicPartyStats.GetValueAddress()->operator[](i)->base;
                    float value = properties.GetBase(i + 2000);
                    attr.Set(value);
                }
                {
                    FloatAttribute &attr = creature->heroicPartyStats.GetValueAddress()->operator[](i)->total;
                    float value = properties.GetTotal(i + 2000);
                    attr.Set(value);
                }
            }
        }
        properties.dirty = false;
    }
}

// FUNCTION: 0x0071E940
CCCreatureStats::CCCreatureStats(CCCreature *c)
    : regenerationAccumulatorMs(0), creature(c), startingPackage(0), perceptionClass(9), perceptionRange(0.0f),
      classHasMana(false), className(TlkString(0u)), race(0), raceName(TlkString(0u)), cooldowns(0),
      activeModalAbilities(0), animationTrees(0)
{
    creatureAbilities = 0;
    appliedStyleCondition = 0xff;
    quickbarCursor = 0;
    RegisterAttributes();
}

// FUNCTION: 0x0071EAC0
void CCCreatureStats::AddAbility(unsigned int ability, int unused, unsigned int itemId)
{
    unsigned int ab = ability;
    int abilityType = GetAbilityType(ab, 0);
    if (abilityType != 0)
    {
        bool had = HasAbility(ab, abilityType);
        if (had)
        {
            if (abilityType != 4)
                return;
            if (itemId == 0xffffffff)
                return;
        }
        else
        {
            int vecType = GetAbilityType(ab, abilityType);
            ECBase::ECDynArray<unsigned int> *vec = (ECBase::ECDynArray<unsigned int> *)GetAbilityList(vecType);
            vec->FindOrAppend(ability);
            CCCreature *cr = creature;
            unsigned int v = cr->CGameObject_data.Get();
            if (cr->GetParty()->IsInParty(v) != 0)
            {
                creature->GetParty()->UpdateSurvival();
            }
            unsigned int local4c = 0;
            g_rules->GetInt(1, ab, 0xde32796d, (int *)&local4c);
            ECBase::ECString local48;
            g_rules->GetString(0x6f, local4c, 0x70f463fa, &local48);
            if (!(unsigned char)animationTrees.map.count(local48))
            {
                creature->ApplyAnimationTree(0, &local48, false);
            }
            int *piVar = &animationTrees.map[local48];
            *piVar = *piVar + 1;
        }
        ECBase::ECString local2c;
        CCItem *item = g_clientExoApp->GetItemById(itemId);
        if (item != 0)
        {
            local2c = item->tagText;
        }
        void *cooldown = Cooldowns()->FindOrCreate(ab, &local2c);
        if (creatureAbilities != 0)
        {
            creatureAbilities->AddOrUpdateInstance(ab, abilityType, itemId, cooldown);
        }
        if (!had && creature->loading == 0)
        {
            ApplyPassive(ab, appliedStyleCondition, true);
            QueueAbilityAcquiredEvent(ab, 1, itemId);
        }
    }
}

// FUNCTION: 0x0071ECD0
void CCCreatureStats::LoadTemplateAbilityList(void *gff, void *structure, int type)
{
    char *label = 0;
    char *label_00 = 0;
    CResGFF *g = (CResGFF *)gff;
    if (type == 2)
    {
        label = "SpellList";
        label_00 = "SpellNumber";
    }
    else if (type == 1)
    {
        label = "TalentList";
        label_00 = "TalentNumber";
    }
    else if (type == 3)
    {
        label = "SkillList";
        label_00 = "SkillID";
    }
    CCCreatureStats *self = this;
    char local_18[20];
    unsigned int local_20;
    int local_1c;
    int iVar1 = g->GetList(local_18, (unsigned int *)structure, label);
    if (iVar1 != 0)
    {
        unsigned int index = 0;
        unsigned int uVar2 = g->GetListCount(local_18);
        if (uVar2 > 0)
        {
            do
            {
                iVar1 = g->GetListElement(&local_20, local_18, index);
                if (iVar1 != 0)
                {
                    uVar2 = g->ReadFieldINT(&local_20, label_00, &local_1c, -1);
                    if (uVar2 != 0xffffffff)
                    {
                        self->AddAbility(uVar2, type, -1);
                    }
                }
                index = index + 1;
                uVar2 = g->GetListCount(local_18);
            } while (index < uVar2);
        }
    }
}

// FUNCTION: 0x0071EDC0
void CCCreatureStats::LoadFromStruct(Gff4::BlockRef *structure)
{
    properties.Load(structure, creature->charType == 1);
    int i = 1;
    const unsigned int *ids = s_abilityListFieldIds;
    int k = 0;
    do
    {
        if (s_abilityListEnabled[i - 1] != 0)
        {
            Gff4::BlockRef local;
            structure->GetStructFieldRef(&local, *ids);
            if (local.block != 0)
            {
                unsigned int j = 0;
                if (local.GetListCount() > 0)
                {
                    do
                    {
                        AddAbility(local.GetListElementDword(j), i, -1);
                        ++j;
                    } while (j < local.GetListCount());
                }
            }
        }
        ++ids;
        ++i;
        ++k;
    } while (k < 4);

    if (structure->HasField(0x4054))
    {
        Gff4::BlockRef local;
        structure->GetStructFieldRef(&local, 0x4054);
        if (local.block != 0)
        {
            activeModalAbilities.Clear(false);
            unsigned int count = local.GetListCount();
            unsigned int j = 0;
            if (count > 0)
            {
                do
                {
                    ForScript_Engine_SetModalAbilityGUI(local.GetListElementDword(j), 1, true);
                    ++j;
                } while (j < count);
            }
        }
    }
    if (creatureAbilities != 0)
    {
        creatureAbilities->LoadQuickbars(structure);
    }
}

// FUNCTION: 0x0071EF00
void CCCreatureStats::RemoveAbility(unsigned int ability, int type, ECBase::ECString *tag, int mode)
{
    unsigned int ab = static_cast<volatile unsigned int &>(ability);
    ECBase::ECString *volatile tg = tag;
    int abilityType = GetAbilityType(ab, type);
    if (HasAbility(ab, abilityType))
    {
        if (mode != 2)
        {
            QueueAbilityAcquiredEvent(ab, -1, -1);
            ApplyPassive(ab, appliedStyleCondition, false);
            {
                ECBase::ECString s;
                if (tag)
                    s = *tag;
                Cooldowns()->Remove(ab, &s);
                ECBase::ECDynArray<unsigned int> *vec =
                    (ECBase::ECDynArray<unsigned int> *)GetAbilityList(GetAbilityType(ab, abilityType));
                vec->RemoveValue(ability);
                CCCreature *cr = creature;
                unsigned int v = cr->CGameObject_data.Get();
                if (cr->GetParty()->IsInParty(v))
                {
                    creature->GetParty()->UpdateSurvival();
                }
                unsigned int local4c = 0;
                g_rules->GetInt(1, ab, 0xde32796d, (int *)&local4c);
                ECBase::ECString t;
                g_rules->GetString(0x6f, local4c, 0x70f463fa, &t);
                if ((unsigned char)animationTrees.map.count(t))
                {
                    animationTrees.map[t] -= 1;
                    if (animationTrees.map[t] == 0)
                    {
                        creature->ApplyAnimationTree(2, &t, false);
                        animationTrees.map.erase(t);
                    }
                }
                CreatureAbilities *ca = creatureAbilities;
                if (ca)
                {
                    if (mode == 1 || (abilityType == 4 && ca->HasQuickslotFor(ab, tg)))
                    {
                        if (mode == 1 && abilityType != 4)
                            ca->RemoveQuickslotsFor(ab, tg);
                        creatureAbilities->DetachInstanceCooldown(ab, abilityType, tg);
                    }
                }
            }
            tag = tg;
        }
        if (mode != 1 && creatureAbilities)
        {
            creatureAbilities->RemoveAbility(ab, abilityType, tag);
        }
        RemoveQueuedAbilityCommands(ab);
    }
}

// FUNCTION: 0x0071F160
void CCCreatureStats::ForScript_CharGen_ClearAbilityList(unsigned int param)
{
    unsigned int end = 0;
    unsigned int start = 0;
    if (param == 0)
    {
        start = 1;
        end = 5;
    }
    else if (param < 4)
    {
        start = param;
        end = param + 1;
    }
    for (unsigned int i = start; i < end; ++i)
    {
        if (i != 4)
        {
            ECBase::ECDynArray<unsigned int> *abilities =
                static_cast<ECBase::ECDynArray<unsigned int> *>(GetAbilityList(i));
            while (abilities->size() > 0)
                RemoveAbility((*abilities)[0], i, 0, 1);
        }
    }
}

// FUNCTION: 0x0071F1F0
void CCCreatureStats::LoadTemplateAbilityLists(void *gff, void *structure)
{
    LoadTemplateAbilityList(gff, structure, 2);
    LoadTemplateAbilityList(gff, structure, 1);
    LoadTemplateAbilityList(gff, structure, 3);
}

// FUNCTION: 0x0071F230
void CCCreatureStats::SetQuickslot(unsigned int slot, int ability, ECBase::ECString tag, CResRef templ)
{
    if (!creatureAbilities)
        return;
    if (ability)
    {

        if (!tag.empty() && !templ.IsNotEmpty())
        {
            if (creature)
            {
                CCItem *item = static_cast<CCItem *>(creature->FindAbilityItem(ability, &tag, false));
                if (item)
                    templ.SetFromWString(item->wsA);
            }
            if (!templ.IsNotEmpty())
                return;
        }

        int type = 0;
        g_rules->GetInt(1, ability, 0xacefc4c2, &type);
        if (type == 3)
            return;
        if (slot == 0xffffffff)
        {
            if (creatureAbilities->HasQuickslotFor(ability, &tag))
                return;
            if (GetAbilityType(ability, 0) == 3)
            {
                slot = creatureAbilities->NextFreeQuickslot(9);
            }
            else
            {
                slot = creatureAbilities->NextFreeQuickslot(0);
            }
        }
        if (slot <= 0x31)
        {
            if (!tag.empty() && g_clientExoApp->GetModule() && g_clientExoApp->GetModule()->field_0x498)
            {
                TutorialControl *tutorial = g_clientExoApp->GetModule()->field_0x498;
                tutorial->SendEvent(0x428, 0);
            }

            Map<int, QuickslotEntry *> &bar = creatureAbilities->quickbars[creatureAbilities->activeQuickbar];
            QuickslotEntry *entry = bar.FindValue(reinterpret_cast<const int &>(slot));
            unsigned int oldAbility = 0;
            ECBase::ECString oldTag;
            if (entry)
            {
                oldAbility = entry->abilityId;
                oldTag = entry->name;
            }
            else
            {
                entry = new QuickslotEntry;
                bar.Insert(reinterpret_cast<const int &>(slot), entry);
            }
            entry->abilityId = ability;
            entry->name = tag;
            entry->resRef.CopyLowered(templ);
            creatureAbilities->quickslotsDirty = true;
            if (oldAbility && GetAbilityType(oldAbility, 0) == 4 && !HasAbilitySource(oldAbility, &oldTag, -1))
            {
                RemoveAbility(oldAbility, 4, &oldTag, 2);
            }
        }
    }
    else
    {
        creatureAbilities->ClearQuickslot(slot);
    }
}

// FUNCTION: 0x0071F520
int CCCreatureStats::LoadFromTemplate(CResGFF *gff, unsigned int *structure, unsigned int flags)
{
    properties.ResetToDefaultsFromTemplate(gff, structure);
    if ((flags & 1) != 0)
    {
        properties.ClearAllModified();
    }
    SetClass((short)LookupPropBase(properties, 0x1b));
    int ok;
    union {
        unsigned char b;
        unsigned int u;
    } def;
    def.b = startingPackage;
    startingPackage = gff->ReadFieldBYTE(structure, "StartingPackage", &ok, def.u);
    LoadTemplateAbilityLists(gff, structure);
    def.u = perceptionClass;
    def.u = gff->ReadFieldBYTE(structure, "PerceptionClass", &ok, def.u);
    if (ok != 0)
    {
        perceptionClass = def.u;
    }
    float range;
    if (g_rules->GetFloat(0x86, def.u, 0x45bd822c, &range))
    {
        perceptionRange = range;
    }
    return 1;
}

const unsigned int CCCreatureStats::s_abilityListFieldIds[4] = {16306, 16305, 16307, 0xffffffff};

const unsigned char CCCreatureStats::s_abilityListEnabled[4] = {1, 1, 1};

// FUNCTION: 0x00538ED0 ECBase::ECList<CooldownEntry *>::Contains
