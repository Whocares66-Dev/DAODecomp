// The original translation unit of the object 0x007F8410..0x007FBC10 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "FilteredGroupedItemView.h"
#include "CCItem.h"
#include "CClientExoApp.h"
#include "ItemFilterAll.h"
#include "ItemFilterWeapons.h"
#include "ItemFilterArmour.h"
#include "ItemFilterAccessories.h"
#include "ItemFilterOther.h"
#include "ItemFilterPlot.h"
#include "ItemFilterBuybackSellback.h"
#include "ItemFilterCrafting.h"
#include <new>
#include "CClientOptions.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCParty.h"
#include "Inventory.h"
#include "ItemIteratorHandle.h"
#include <algorithm>
#include "ECBase/ECDynArrayOps.h"

template <> bool ECBase::ECDynArray<SmartData::Attribute<int> >::Contains(const SmartData::Attribute<int> &);

extern CClientOptions *g_ClientOptions;

typedef FilteredGroupedItemView::Entry ItemViewEntry;

typedef Map<unsigned int, ItemFilter *>::Tree FilterEntries;

typedef FilterEntries::_Mybase FilterTree;

template __declspec(noinline) void FilterTree::_Erase(FilterTree::_Nodeptr);

template __declspec(noinline) FilterTree::iterator FilterTree::erase(FilterTree::iterator, FilterTree::iterator);

#include "IGUISystem.h"
#include "GUI/GUIScene.h"

Messages::ClassInfo FilteredGroupedItemView::s_classInfo = {-1, 0};

static __forceinline void RegisterEntryMember(FilteredGroupedItemView::MemberTable *table, const ECBase::ECString &name,
                                              SmartData::IAttribute *member)
{
    unsigned int key = Crc32Wide(name.c_str(), name.size());
    table->AddMember(key, member);
    table->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

inline ItemFilterBuybackSellback::ItemFilterBuybackSellback()
{
}

inline ItemFilterCrafting::ItemFilterCrafting()
{
}

// FUNCTION: 0x007F8410
bool FilteredGroupedItemView::EntryOrder::operator()(Entry &a, Entry &b) const
{
    bool result = true;
    unsigned int idA = a.item.Get();
    CCItem *itemA = g_clientExoApp->GetItemById(idA);
    unsigned int idB = b.item.Get();
    CCItem *itemB = g_clientExoApp->GetItemById(idB);
    if (itemA != 0 && itemB != 0)
    {
        int groupA = itemA->invSubgroup;
        int groupB = itemB->invSubgroup;
        if (groupA == groupB)
        {
            int costB = itemB->cost.Get();
            int costA = itemA->cost.Get();
            if (costA < costB)
            {
                result = false;
            }
        }
        else if (groupA < groupB)
        {
            if (groupA == 0)
            {
                result = false;
            }
        }
        else if (groupB != 0)
        {
            result = false;
        }
    }
    return result;
}

// FUNCTION: 0x007F84A0
FilteredGroupedItemView::Entry::Entry() : item(0xffffffff), groupSize(0), abilityInstance(0)
{
}

// FUNCTION: 0x007F8540 FilteredGroupedItemView::Entry::~Entry
void EmitFilteredGroupedItemViewEntryDestructor(ItemViewEntry *entry)
{
    entry->FilteredGroupedItemView::Entry::~Entry();
}

// FUNCTION: 0x007F85C0
FilteredGroupedItemView::MemberTable *FilteredGroupedItemView::GetEntry(unsigned int index)
{
    return &entries[index];
}

// FUNCTION: 0x007F8640
FilteredGroupedItemView::Entry::Entry(const Entry &other)
    : item(other.item), groupSize(other.groupSize), abilityInstance(other.abilityInstance)
{
    RegisterEntryMember(this, L"Item", &item);
    RegisterEntryMember(this, L"GroupSize", &groupSize);
    RegisterEntryMember(this, L"AbilityInstance", &abilityInstance);
}

static __forceinline AbilityInstance *const &EmptyAbility(unsigned int &itemId)
{
    // VC8 reuses the item argument's stack slot for the null ability reference.
    itemId = 0;
    return reinterpret_cast<AbilityInstance *const &>(itemId);
}

// FUNCTION: 0x007F8800
FilteredGroupedItemView::Entry::Entry(unsigned int item, int groupSize)
    : item(item), groupSize(groupSize), abilityInstance(EmptyAbility(item))
{
    RegisterEntryMember(this, L"Item", &this->item);
    RegisterEntryMember(this, L"GroupSize", &this->groupSize);
    RegisterEntryMember(this, L"AbilityInstance", &abilityInstance);
}

// FUNCTION: 0x007F89C0
int FilteredGroupedItemView::GetEntryCount()
{
    const Entry *first = entries.RawFirst();
    if (first == 0)
    {
        return 0;
    }
    return entries.RawLast() - first;
}

static __forceinline void CallBaseNoOp(void *self, void *arg)
{
    static_cast<Messages::Observer *>(self)->Messages::Observer::OnNotifierDestroyed(arg);
}

// FUNCTION: 0x007F89E0
FilteredGroupedItemView::Entry &FilteredGroupedItemView::Entry::operator=(const Entry &other)
{
    // The base assignment folds to a no-op (0x00455850) in the executable.
    CallBaseNoOp(this, const_cast<Entry *>(&other));
    item = other.item;
    groupSize = other.groupSize;
    abilityInstance = other.abilityInstance;
    return *this;
}

// FUNCTION: 0x007F8DD0
bool FilteredGroupedItemView::EntryNameLess::operator()(const Entry &a, const Entry &b)
{
    bool result = true;
    unsigned int idA = const_cast<Entry &>(a).item.Get();
    CCItem *itemA = g_clientExoApp->GetItemById(idA);
    unsigned int idB = const_cast<Entry &>(b).item.Get();
    CCItem *itemB = g_clientExoApp->GetItemById(idB);
    if (itemA != 0 && itemB != 0)
    {
        ECBase::ECString *textA = itemA->nameAttribute.GetValueAddress()->GetText();
        ECBase::ECString *textB = itemB->nameAttribute.GetValueAddress()->GetText();
        result = textA->compare(*textB) < 0;
    }
    return result;
}

// FUNCTION: 0x007F8E70 std::vector<FilteredGroupedItemView::Entry>::_Destroy
template void std::vector<ItemViewEntry>::_Destroy(pointer, pointer);

// FUNCTION: 0x007F8EA0 std::vector<FilteredGroupedItemView::Entry>::_Tidy
template void std::vector<ItemViewEntry>::_Tidy();

// FUNCTION: 0x007F93A0
template <> void Map<unsigned int, ItemFilter *>::DeleteValues()
{
    for (Tree::iterator it = entries.begin(); it != entries.end(); ++it)
        delete it->second;
    entries.clear();
}

// FUNCTION: 0x007F9430 std::vector<FilteredGroupedItemView::Entry>::~vector
template std::vector<ItemViewEntry>::~vector();

// FUNCTION: 0x007F9910 std::vector<FilteredGroupedItemView::Entry>::erase
template std::vector<ItemViewEntry>::iterator std::vector<ItemViewEntry>::erase(iterator, iterator);

// FUNCTION: 0x007F9FD0 std::vector<FilteredGroupedItemView::Entry>::clear
template void std::vector<ItemViewEntry>::clear();

// FUNCTION: 0x007FA010 std::vector<FilteredGroupedItemView::Entry>::_Ufill
template ItemViewEntry *std::vector<ItemViewEntry>::_Ufill(pointer, size_type, const ItemViewEntry &);

// FUNCTION: 0x007FA110 std::vector<FilteredGroupedItemView::Entry>::reserve
template void std::vector<ItemViewEntry>::reserve(size_type);

// FUNCTION: 0x007FA250 std::vector<FilteredGroupedItemView::Entry>::_Buy
template bool std::vector<ItemViewEntry>::_Buy(size_type);

// FUNCTION: 0x007FA2A0 std::vector<FilteredGroupedItemView::Entry>::_Insert_n
template void std::vector<ItemViewEntry>::_Insert_n(iterator, size_type, const ItemViewEntry &);

// FUNCTION: 0x007FA640
template <> void ECBase::ECDynArray<FilteredGroupedItemView::Entry>::ReserveIfAboveSize(unsigned int count)
{
    if (count > size())
        reserve(count);
}

// FUNCTION: 0x007FA680 std::vector<FilteredGroupedItemView::Entry>::operator=
template std::vector<ItemViewEntry> &std::vector<ItemViewEntry>::operator=(const std::vector<ItemViewEntry> &);

// FUNCTION: 0x007FA810 std::vector<FilteredGroupedItemView::Entry>::resize
template void std::vector<ItemViewEntry>::resize(size_type, ItemViewEntry);

// FUNCTION: 0x007FA930 std::vector<FilteredGroupedItemView::Entry>::insert
template std::vector<ItemViewEntry>::iterator std::vector<ItemViewEntry>::insert(iterator, const ItemViewEntry &);

// FUNCTION: 0x007FAB30 std::vector<FilteredGroupedItemView::Entry>::push_back
template void std::vector<ItemViewEntry>::push_back(const ItemViewEntry &);

// FUNCTION: 0x007FAD30 ECBase::ECDynArray<FilteredGroupedItemView::Entry>::ECDynArray
template ECBase::ECDynArray<ItemViewEntry>::ECDynArray(unsigned int);

// FUNCTION: 0x007FADB0 ECBase::ECDynArray<FilteredGroupedItemView::Entry>::Clear
template void ECBase::ECDynArray<FilteredGroupedItemView::Entry>::Clear(bool);

// FUNCTION: 0x007FAEB0
FilteredGroupedItemView::FilteredGroupedItemView(void *itemSource)
    : itemSource(static_cast<ItemLocation *>(itemSource)), activeFilter(0), entries(0), creatureId(0xffffffff)
{
    filters.entries.insert(FilterEntries::value_type(0, new ItemFilterAll()));
    filters.entries.insert(FilterEntries::value_type(1, new ItemFilterWeapons()));
    filters.entries.insert(FilterEntries::value_type(2, new ItemFilterArmour()));
    filters.entries.insert(FilterEntries::value_type(3, new ItemFilterAccessories()));
    filters.entries.insert(FilterEntries::value_type(4, new ItemFilterOther()));
    filters.entries.insert(FilterEntries::value_type(6, new ItemFilterPlot()));
    filters.entries.insert(FilterEntries::value_type(7, new ItemFilterBuybackSellback()));
    filters.entries.insert(FilterEntries::value_type(5, new ItemFilterCrafting()));
}

// FUNCTION: 0x007FB140
inline DAO_IMPLEMENT_CLASS_INFO(FilteredGroupedItemView, SmartData::SmartObject::StaticClassInfo())

    // FUNCTION: 0x007FB1A0
    Messages::ClassInfo *FilteredGroupedItemView::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x007FB1B0
void FilteredGroupedItemView::RegisterClass()
{
    Messages::ClassInfo *info = StaticClassInfo();
    if (info->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
    }
}

// FUNCTION: 0x007FB3A0 ECBase::ECDynArray<FilteredGroupedItemView::Entry>::ECDynArray
template ECBase::ECDynArray<ItemViewEntry>::ECDynArray(const ECBase::ECDynArray<ItemViewEntry> &);

// FUNCTION: 0x007FB400
FilteredGroupedItemView::FilteredGroupedItemView(const FilteredGroupedItemView &other)
    : SmartObject(other), itemSource(other.itemSource), activeFilter(other.activeFilter), entries(other.entries),
      creatureId(other.creatureId), filters(other.filters)
{
}

// FUNCTION: 0x007FB4B0
FilteredGroupedItemView::~FilteredGroupedItemView()
{
    filters.DeleteValues();
}

static __forceinline bool IsKnownRecipe(CCItem *item)
{
    if (item && item->baseItemId.Get() == 108 && g_clientExoApp->GetParty() && g_clientExoApp->GetParty()->inventory)
    {
        Inventory *inventory = g_clientExoApp->GetParty()->inventory;
        return inventory->craftingRecipes.GetValueAddress()->Contains(item->recipeId);
    }
    return false;
}

// FUNCTION: 0x007FB570
void FilteredGroupedItemView::Refresh(ItemLocation *loc)
{
    if (!loc)
        loc = itemSource;
    entries.Clear(false);
    entries.ReserveIfAboveSize(loc->ItemLocation::GetItemCount());
    bool disableGrouping = g_ClientOptions->debugOptions.disableItemGrouping.Get();
    unsigned int previousGroup = 0;
    CCCreatureStats *stats = 0;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature)
        stats = creature->GetStats();
    ECBase::ECDynArray<CCItem *> items(0);
    items.ReserveIfAboveSize(loc->ItemLocation::GetItemCount());
    for (ItemIteratorHandle it(loc); it.IsValid();)
    {
        CCItem *current = it.handle ? it.handle->Current() : 0;
        if ((!activeFilter || activeFilter->Accept(current)) && !IsKnownRecipe(current))
        {
            items.push_back(it.handle ? it.handle->Current() : 0);
        }
        if (it.handle)
            it.handle->Next();
    }
    for (unsigned i = 0; i < items.size(); ++i)
    {
        unsigned int index = items.size() - i - 1;
        CCItem *item = items[index];
        unsigned int group = item->stackingGroupId.Get();
        do
        {
            if (group != 0 && group == previousGroup && !disableGrouping)
            {
                Entry &entry = entries[entries.InlineSize() - 1];
                entry.groupSize += 1;
                if (item->newlyAcquired.Get())
                {
                    Entry &groupedEntry = entries[entries.InlineSize() - 1];
                    CCItem *other = g_clientExoApp->GetItemById(groupedEntry.item.Get());
                    if (other)
                        other->newlyAcquired.Set(true);
                }
                break;
            }
            unsigned int id = item->CGameObject_data.Get();
            entries.push_back(Entry(id, 1));
            previousGroup = group;
        } while (false);
        if (stats)
        {
            SmartData::Attribute<AbilityInstance *, SmartData::PointerMemberLookup> &destination =
                entries[entries.InlineSize() - 1].abilityInstance;
            int ability = item->abilityId.Get();
            destination.Set(static_cast<AbilityInstance *>(
                stats->GetAbilityGuiInfo(ability, reinterpret_cast<int>(&item->tagText))));
        }
        else
        {
            entries[entries.InlineSize() - 1].abilityInstance.Set(0);
        }
    }
    switch (loc->GetSortMode())
    {
    case 0:
        std::sort(std::_Checked_base(entries.begin()), std::_Checked_base(entries.end()), EntryOrder());
        break;
    case 1:
        std::sort(std::_Checked_base(entries.begin()), std::_Checked_base(entries.end()), EntryNameLess());
        break;
    }
}

// FUNCTION: 0x007FBB20
SmartData::SmartObject *FilteredGroupedItemView::Clone()
{
    return new FilteredGroupedItemView(*this);
}

// FUNCTION: 0x007FBBB0
void FilteredGroupedItemView::SetFilter(ItemFilter *filter)
{
    ItemLocation *location = itemSource;
    activeFilter = filter;
    Refresh(location);
}

// FUNCTION: 0x007FBBD0
void FilteredGroupedItemView::SetFilterByKey(unsigned int key)
{
    SetFilter(filters.entries[key]);
}

// FUNCTION: 0x007FBBF0
void FilteredGroupedItemView::SetCreatureId(unsigned int creatureId)
{
    this->creatureId = creatureId;
    Refresh(itemSource);
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
