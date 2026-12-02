#include "AbilityChains.h"
#include "Ability.h"
#include "AbilityGUIInfo.h"
#include "AbilityInstance.h"
#include "AbilityTreeNode.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "Core/ListQueue.h"
#include "CreatureAbilities.h"
#include "CRules.h"
#include "DeletingMap.h"
#include "GuiAbilityRecords.h"
#include "ResRef.h"

int __cdecl GetAbilityType(unsigned int ability, int hint);
extern CRules *g_rules;
extern DeletingMap<unsigned int, Ability *> g_guiAbilityRecords;

template <> ECBase::ECDynArray<AbilityChains *>::ECDynArray(unsigned int count);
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
template <> void std::vector<AbilityGUIInfo *>::push_back(AbilityGUIInfo *const &value);
template <> void std::list<Ability *>::push_back(Ability *const &value);
template <> __declspec(noalias) std::pair<std::list<Ability *>::iterator, bool>::pair();
template <> __declspec(noalias) Ability **ECBase::ECList<Ability *>::GetFirst(Cursor *cursor);
template <> __declspec(noalias) Ability **ECBase::ECList<Ability *>::GetNext_0xC(Cursor *cursor);
template <> __declspec(noalias) ECBase::ECList<Ability *>::Cursor ECBase::ECList<Ability *>::erase(Cursor *cursor);
extern "C" __declspec(noalias) void __cdecl _invalid_parameter_noinfo();

template <> inline __declspec(noinline) int SmartData::Attribute<int>::Get() throw()
{
    return this->value;
}

template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() throw()
{
    return this->value;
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
        SmartData::Attribute<ECBase::ECDynArray<AbilityInstance *> > *list =
            reinterpret_cast<CreatureAbilities *>(this)->GetInstanceList(hint);
        list->GetValueAddress()->push_back(result);
        list->NotifyObservers();
    }
    return result;
}

__forceinline AbilityChains::AbilityChains(Ability *const &ability) : children(0), data(ability)
{
}

// FUNCTION: 0x0062DAB0
AbilityChains *AbilityChains::CreateNode(Ability *ability)
{
    AbilityChains *result = new AbilityChains(ability);
    if (result != 0)
    {
        children.push_back(static_cast<AbilityChains *>(result));
    }
    return result;
}

static __forceinline Ability *&CurrentAbility(ECBase::ECList<Ability *> *list,
                                              const ECBase::ECList<Ability *>::Cursor *__restrict cursor)
{
    if (cursor->second)
    {
        return *cursor->first;
    }
    return list->unkC;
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
            children[index]->AddNodeRecursive(list, depth);
        }
    }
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
        children[i]->Walk(stats, chain, out, nextDepth, mask);
        s_justClosed = true;
    }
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
        reinterpret_cast<AbilityChains *>(&s_talentRoot)->AddNodeRecursive(&talents, 1);
        reinterpret_cast<AbilityChains *>(&s_skillRoot)->AddNodeRecursive(&skills, 1);
        reinterpret_cast<AbilityChains *>(&s_spellRoot)->AddNodeRecursive(&spells, 1);
        s_built = 1;
    }
}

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
    reinterpret_cast<AbilityChains *>(root)->Walk(stats, chain, &index, 0, mask);
    chain->NotifyObservers();
}

typedef ECBase::ECDynArray<Elem8> ChainEntries;
template <> ECBase::ECDynArray<Elem8>::ECDynArray(unsigned int);
template <> bool ChainEntries::Contains(const Elem8 &);
template __declspec(noinline) void std::vector<Elem8>::push_back(const Elem8 &);
template <> unsigned int std::vector<Elem8>::size() const;

static __forceinline Elem8 &ChainEntryAt(ChainEntries &entries, unsigned int index)
{
    return index < entries.InlineSize() ? entries.CheckedAt(index) : AbilityChains::s_outOfRangeEntry;
}

// FUNCTION: 0x0062E2C0
ChainEntries AbilityChains::CollectEntriesNotIn(ChainEntries *list, ChainEntries *previous)
{
    ChainEntries result(0);
    if (!previous->IsEmpty())
    {
        result.Reserve(previous->InlineSize());
        for (unsigned int i = 0; i < previous->size(); ++i)
        {
            if (!list->Contains(ChainEntryAt(*previous, i)))
            {
                Elem8 &entry = ChainEntryAt(*previous, i);
                if (result.IndexOf(entry) == -1)
                    result.push_back(entry);
            }
        }
    }
    return result;
}

unsigned char AbilityChains::s_built;
