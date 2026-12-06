// The original translation unit of the object 0x0073F5C0..0x00740AF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "Inventory.h"
#include "ItemLocation.h"
#include "SmartData/Attribute.h"
#include "Backpack.h"
#include "ECBase/ECDynArray.h"
#include "Money.h"
#include "PlotItems.h"
#include "CCItem.h"
#include "ListItemIteratorImpl.h"
#include "Gff4/BlockRef.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerMemberLookup.h"
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CResRef.h"
#include "CRules.h"
#include "ItemMove.h"
#include <vector>
#include "Gff4/Template.h"
#include "Gff4/FieldIds.h"

template <class T> void ECBase::ECDynArray<T>::append(const ECDynArray *other)
{
    size_t extra = 0;
    size_t current = this->size();
    extra = other->size();
    this->reserve(current + extra);
    this->insert(this->end(), other->begin(), other->end());
}

typedef SmartData::Attribute<int> RecipeAttr;

typedef ECBase::ECDynArray<RecipeAttr> RecipeArray;

extern CRules *g_rules;

// out of line in the exe
template <> __declspec(noalias) RecipeAttr::Attribute(const int &value) throw();

// Defined in src/Game/CCCreatureTextHelpers.cpp (folds with 0x006BFB00).
template <> ECBase::ECString SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::GetText();
template <> ECBase::ECString SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::GetText();
template <> ECBase::ECString SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::GetText();

// FUNCTION: 0x0073FC10
template <>
inline __declspec(noinline) void *SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    Backpack *c = this->value;
    if (c != 0)
    {
        void *p = ::operator new(0xc);
        if (p != 0)
        {
            SmartData::PointerArrayMemberIteratorImpl<Backpack> *iterator =
                static_cast<SmartData::PointerArrayMemberIteratorImpl<Backpack> *>(p);
            iterator->view = static_cast<Backpack *>(c);
            new (p) SmartData::PointerArrayMemberIteratorImpl<Backpack>;
            iterator->index = 0;
            return iterator;
        }
    }
    return 0;
}

// FUNCTION: 0x0073FC40
template <>
inline __declspec(noinline) void *SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup,
                                                       SmartData::InternalStorage,
                                                       SmartData::ObserverNotification>::CreateMemberIterator()
{
    PlotItems *v = value;
    if (v != 0)
    {
        SmartData::PointerArrayMemberIteratorImpl<PlotItems> *result =
            static_cast<SmartData::PointerArrayMemberIteratorImpl<PlotItems> *>(
                ::operator new(sizeof(SmartData::PointerArrayMemberIteratorImpl<PlotItems>)));
        if (result != 0)
        {
            result->view = v;
            new (result) SmartData::PointerArrayMemberIteratorImpl<PlotItems>;
            result->index = 0;
            return result;
        }
    }
    return 0;
}

template <>
inline __declspec(noinline) RecipeArray *SmartData::Attribute<RecipeArray,
                                                              SmartData::IndexedMemberLookup>::GetValueAddress()
{
    return &GetRef();
}

template <>
inline __declspec(noinline) Backpack **SmartData::Attribute<Backpack *,
                                                            SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &GetRef();
}

template <>
inline __declspec(noinline) PlotItems **SmartData::Attribute<PlotItems *,
                                                             SmartData::IndexedPointerMemberLookup>::GetValueAddress()
{
    return &GetRef();
}

template <>
inline __declspec(noinline) Money **SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::GetValueAddress()
{
    return &GetRef();
}

static __forceinline bool IsPartyInventory(unsigned int owner)
{
    CCParty *party = g_clientExoApp->GetParty();
    return owner == party->CGameObject_data.Get();
}

// FUNCTION: 0x0073F5C0
bool Inventory::SameKey(const ItemLocationKey &current, const ItemLocationKey &requested) const
{
    return const_cast<Inventory *>(this)->backpack.Get()->SameKey(current, requested);
}

// FUNCTION: 0x0073F5E0
CCItem *Inventory::GetItemByIndex(unsigned int index)
{
    return backpack.Get()->GetItemByIndex(index);
}

// FUNCTION: 0x0073F600
bool Inventory::CanAdd(CCItem *item, const ItemLocationKey &location)
{
    if (item->plot != 0)
        return true;
    if (item->GetBaseItem() == 0x11)
        return true;
    return backpack.Get()->CanAddChecked(item, location);
}

// FUNCTION: 0x0073F640
bool Inventory::CanRemove(CCItem *item)
{
    if (item->plot != 0)
        return true;
    if (item->GetBaseItem() == 0x11)
        return true;
    return backpack.Get()->CanRemoveChecked(item);
}

// FUNCTION: 0x0073F670
int Inventory::GetItemCount()
{
    return backpack.Get()->ItemLocation::GetItemCount();
}

// FUNCTION: 0x0073F680
unsigned char Inventory::ContainsItem(void *item)
{
    if (((CCItem *)item)->plot != 0)
        return plotItems.Get()->ContainsItemOrFalse(item);
    if (((CCItem *)item)->GetBaseItem() == 0x11)
        return 0;
    return backpack.Get()->ContainsItemOrFalse(item);
}

// FUNCTION: 0x0073F6D0
CCItem *Inventory::GetItemAtLocation(const ItemLocationKey &location)
{
    return backpack.Get()->GetItemAt(location);
}

struct ItemLocationKeySlot
{
    ItemLocationKey *slot;
};

static __forceinline void *operator new(size_t, ItemLocationKeySlot dst)
{
    return dst.slot;
}

// FUNCTION: 0x0073F6F0
ItemLocationKey *Inventory::FindItemLocation(ItemLocationKey *out, CCItem *item)
{
    // Pass the existing result buffer as the callee's hidden return slot.
    __assume(out != 0);
    ItemLocationKeySlot slot = {out};
    new (slot) ItemLocationKey(backpack.Get()->FindItemLocationOrInvalid(item));
    return out;
}

// FUNCTION: 0x0073F710
ItemLocationKey Inventory::FindLocationFor(CCItem *item)
{
    if (item->plot != 0)
        return plotItems.Get()->FindLocationForOrInvalid(item);
    if (item->GetBaseItem() == 0x11)
        return ItemLocation::s_invalidLocation;
    return backpack.Get()->FindLocationForOrInvalid(item);
}

// FUNCTION: 0x0073F7A0
void Inventory::SaveEmpty(Gff4::BlockRef *saveStruct)
{
    backpack.Get()->SaveEmpty(saveStruct);
    plotItems.Get()->SaveEmpty(saveStruct);
    money.Get()->SaveEmpty(saveStruct);
}

// FUNCTION: 0x0073FC70
void Inventory::Save(Gff4::BlockRef *structure)
{
    backpack.Get()->Save(structure);
    plotItems.Get()->Save(structure);
    money.Get()->Save(structure);
    Gff4::BlockRef *blk = structure;
    if (!blk->HasField(Gff4::FieldId::SavegameCraftingRecipeList))
        return;
    Gff4::BlockRef outRef;
    blk->GetStructFieldRef(&outRef, Gff4::FieldId::SavegameCraftingRecipeList);
    if (outRef.block == 0)
        return;
    RecipeArray *rec = craftingRecipes.GetValueAddress();
    unsigned int n = rec->size();
    outRef.ResizeList(n);
    unsigned int k = 0;
    while (k < n)
    {
        int v = (*rec)[k].Get();
        outRef.SetListElementDword(k, &v);
        ++k;
    }
}

// FUNCTION: 0x0073FE00
CCItem *Inventory::CraftRecipe(int recipe)
{
    int counts[4];
    bool missing;
    {
        RecipeAttr key(recipe);
        missing = !craftingRecipes.GetValueAddress()->Contains(key);
    }

    if (!missing)
    {
        C2DASource *table = g_rules->gdaStore->FindTable(0x90);
        if (table)
        {
            const int rowId = recipe;
            table->GetIntByRowId(rowId, 0xf0bbe6cd, &counts[0]);
            table->GetIntByRowId(rowId, 0xdb96b50e, &counts[1]);
            table->GetIntByRowId(rowId, 0xc28d844f, &counts[2]);
            table->GetIntByRowId(rowId, 0x8dcc1288, &counts[3]);

            ECBase::ECString tags[4];
            table->GetStringByRowId(rowId, 0xaa61c415, &tags[0]);
            table->GetStringByRowId(rowId, 0x814c97d6, &tags[1]);
            table->GetStringByRowId(rowId, 0x9857a697, &tags[2]);
            table->GetStringByRowId(rowId, 0xd7163050, &tags[3]);

            ItemLocation *loc = backpack.Get();
            for (unsigned i = 0; i < 4; ++i)
            {
                if (counts[i] > 0 && loc->CountByTag(tags[i]) < counts[i])
                    return 0;
            }

            {
                ECBase::ECString name;
                table->GetStringByRowId(rowId, 0x781ea8e1, &name);
                CCItem *item = new CCItem(-1, 0);
                if (item)
                {
                    int loaded;
                    {
                        CResRef ref(name);
                        loaded = item->LoadTemplate(&ref, false, 0);
                    }
                    if (!loaded)
                    {
                        delete item;
                        return 0;
                    }

                    item->wsD = name;
                    for (unsigned j = 0; j < 4; ++j)
                    {
                        int remaining = counts[j];
                        while (remaining > 0)
                        {
                            CCItem *ingredient = loc->FindByTag(tags[j]);
                            if (!ingredient)
                                break;

                            if (ingredient->IsStackable())
                            {
                                int take = ingredient->stackSize.Get();
                                if (take >= remaining)
                                    take = remaining;
                                if (take)
                                    remaining -= take;
                                ItemMove move = loc->Remove(ingredient, take);
                                if (move.item)
                                    move.item->ForScript_DestroyObject(0);
                            }
                            else
                            {
                                --remaining;
                                ItemMove move = loc->Remove(ingredient, -1);
                                if (move.item)
                                    move.item->ForScript_DestroyObject(0);
                            }
                        }
                    }
                    loc->AddItemFindingPlace(item);
                    return item;
                }
            }
        }
    }
    return 0;
}

// FUNCTION: 0x00740200
Inventory::~Inventory()
{
    delete backpack.Get();
    delete plotItems.Get();
    delete money.Get();
}

// FUNCTION: 0x00740300
ItemMove Inventory::Remove(CCItem *item, int count)
{
    ItemMove result;
    if (item != 0)
    {
        if (item->plot != 0)
        {
            result = (*plotItems.GetValueAddress())->Remove(item, count);
        }
        else if (item->GetBaseItem() == 0x11)
        {
            // Exe quirk: passes count directly to Money::Subtract(count) even when count == -1 ("remove all"), adding 1
            // copper.
            (*money.GetValueAddress())->Subtract(count);
            result.item = item;
            result.success = 1;
            result.itemChanged = 1;
        }
        else
        {
            result = (*backpack.GetValueAddress())->Remove(item, count);
        }
    }
    return result;
}

// FUNCTION: 0x00740430
ItemMove Inventory::RemoveByTag(const ECBase::ECString &tag, int count)
{
    ItemMove result = (*backpack.GetValueAddress())->RemoveByTag(tag, count);
    if (!result.success || count == -1)
    {
        ItemMove more = (*plotItems.GetValueAddress())->RemoveByTag(tag, count);
        result.displaced.append(&more.displaced);
        result.success |= more.success;
    }
    return result;
}

// FUNCTION: 0x00740530
void *Inventory::CreateIterator()
{
    ECBase::ECDynArray<void *> items(0);
    backpack.Get()->AppendItemsTo(&items);
    plotItems.Get()->AppendItemsTo(&items);
    return new ListItemIteratorImpl(&items);
}

// FUNCTION: 0x007405E0
Inventory::Inventory(unsigned int ownerId, int arg2, int arg3)
    : ItemLocation(ownerId), backpack((Backpack *)0), plotItems((PlotItems *)0), money((Money *)0),
      craftingRecipes(RecipeArray(0))
{
    Inventory *self = this;
    self->backpack.Set(new Backpack(ownerId, arg2, arg3));
    self->plotItems.Set(new PlotItems(ownerId));
    self->money.Set(new Money(ownerId));
}

// FUNCTION: 0x00740750
void __cdecl Inventory::SaveSchema(Gff4::Template *schema, void *arg2)
{
    Backpack::SaveSchema(schema, arg2);
    DeclarePlotItemsField(schema, arg2);
    Money::SaveSchema(schema, arg2);
    schema->AddField(Gff4::FieldId::SavegameCraftingRecipeList, Gff4::FieldType(0x80000005));
}

// FUNCTION: 0x00740790
void Inventory::Load(Gff4::BlockRef *saveStruct)
{
    backpack.Get()->Load(saveStruct);
    plotItems.Get()->Load(saveStruct);
    money.Get()->Load(saveStruct);
    if (saveStruct->HasField(Gff4::FieldId::SavegameCraftingRecipeList))
    {
        Gff4::BlockRef list;
        saveStruct->GetStructFieldRef(&list, Gff4::FieldId::SavegameCraftingRecipeList);
        if (list.block != 0)
        {
            RecipeArray *recipes = craftingRecipes.GetValueAddress();
            recipes->Clear(false);
            unsigned int count = list.GetListCount();
            unsigned int n = 0;
            if (count > 0)
            {
                do
                {
                    {
                        int value = list.GetListElementDword(n);
                        RecipeAttr attr(value);
                        if (recipes->IndexOf(attr) == -1)
                            recipes->push_back(attr);
                    }
                    n = n + 1;
                } while (n < count);
            }
        }
    }
}

// FUNCTION: 0x007408B0
void Inventory::LearnRecipe(int recipe)
{
    {
        RecipeAttr attr(recipe);
        RecipeArray *recipes = craftingRecipes.GetValueAddress();
        if (recipes->IndexOf(attr) == -1)
            recipes->push_back(attr);
    }
    craftingRecipes.NotifyObservers();
}

// FUNCTION: 0x00740950
ItemMove Inventory::Add(CCItem *item, const ItemLocationKey &location)
{
    ItemMove result;
    if (item != 0)
    {
        if (item->plot != 0)
        {
            result = (*plotItems.GetValueAddress())->Add(item, location);
        }
        else if (item->GetBaseItem() == 0x11 && IsPartyInventory(ownerId))
        {
            int amount = item->stackSize.Get();
            (*money.GetValueAddress())->Add(amount);
            delete item;
            result.item = 0;
            result.success = 1;
            result.itemChanged = 1;
        }
        else if (item->baseItemId.Get() == 0x6c)
        {
            LearnRecipe(item->recipeId.Get());
            delete item;
            result.item = 0;
            result.success = 1;
            result.itemChanged = 1;
        }
        else
        {
            result = (*backpack.GetValueAddress())->Add(item, location);
        }
    }
    return result;
}

// Folded trivial overrides (Stub::ReturnFalse 0x005C5E80, Stub::NoOp_8 0x00738C90, Stub::NoOp_4 0x00455850).
bool Inventory::vf1C()
{
    return false;
}

void Inventory::AddAt(CCItem *, const ItemLocationKey &)
{
}

void Inventory::RemoveItem(CCItem *)
{
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// FUNCTION: 0x0073F7F0 SmartData::Attribute<Backpack *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0073F820 SmartData::Attribute<AbilityInstance *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// FUNCTION: 0x0073F870
template <> void *SmartData::IndexedPointerMemberLookup<Backpack *>::GetMemberName(Backpack *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0073F8F0
template <> bool SmartData::PointerArrayMemberIteratorImpl<Equipment>::IsValid()
{
    return index >= 0 && index < location->CountItems();
}

// FUNCTION: 0x0073F920 SmartData::Attribute<PlotItems *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0073F960
template <> void *SmartData::IndexedPointerMemberLookup<PlotItems *>::GetMemberName(PlotItems *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x0073F9E0 SmartData::Attribute<Money *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x0073FA50 SmartData::Attribute<Backpack *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0073FAB0 SmartData::Attribute<Backpack *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0073FAD0 SmartData::Attribute<PlotItems *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x0073FB30 SmartData::Attribute<PlotItems *,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x0073FB50 SmartData::Attribute<Money *,SmartData::PointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

namespace SmartData
{
template <> bool PointerArrayMemberIteratorImpl<Backpack>::IsValid()
{
    return index >= 0 && index < location->CountItems();
}
template <> void *PointerArrayMemberIteratorImpl<Backpack>::GetValue()
{
    return location->GetItemAttributeByIndex(index);
}
template <> bool PointerArrayMemberIteratorImpl<Inventory>::IsValid()
{
    return index >= 0 && index < location->CountItems();
}
template <> void *PointerArrayMemberIteratorImpl<Inventory>::GetValue()
{
    return location->GetItemAttributeByIndex(index);
}
template <> bool PointerArrayMemberIteratorImpl<PlotItems>::IsValid()
{
    return index >= 0 && index < location->CountItems();
}
template <> void *PointerArrayMemberIteratorImpl<PlotItems>::GetValue()
{
    return location->GetItemAttributeByIndex(index);
}
} // namespace SmartData

template <> ECBase::ECString SmartData::Attribute<Backpack *, SmartData::IndexedPointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}

template <> ECBase::ECString SmartData::Attribute<Money *, SmartData::PointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}

template <> ECBase::ECString SmartData::Attribute<PlotItems *, SmartData::IndexedPointerMemberLookup>::GetText()
{
    ECBase::ECString result;
    ECBase::ECString::AssignInt(reinterpret_cast<int>(Get()), &result);
    return result;
}
