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
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/PointerMemberLookup.h"
#include <vector>

typedef SmartData::Attribute<int> RecipeAttr;
typedef ECBase::ECDynArray<RecipeAttr> RecipeArray;

// out of line in the exe
template<> std::vector<void*>::vector(size_type);
template<> __declspec(nothrow) void std::vector<void*>::_Tidy();

// FUNCTION: 0x0073F5C0
bool Inventory::SameKey(const ItemLocationKey& current, const ItemLocationKey& requested) const
{
    return const_cast<Inventory*>(this)->backpack.Get()->SameKey(current, requested);
}

// FUNCTION: 0x0073F5E0
CCItem* Inventory::GetItemByIndex(unsigned int index)
{
    return backpack.Get()->GetItemByIndex(index);
}

// FUNCTION: 0x0073F600
bool Inventory::CanAdd(CCItem* item, const ItemLocationKey& location)
{
    if (item->plot != 0)
        return true;
    if (item->GetBaseItem() == 0x11)
        return true;
    return backpack.Get()->CanAddChecked(item, location);
}

// FUNCTION: 0x0073F640
bool Inventory::CanRemove(CCItem* item)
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
unsigned char Inventory::ContainsItem(void* item)
{
    if (((CCItem*)item)->plot != 0)
        return plotItems.Get()->ContainsItemOrFalse(item);
    if (((CCItem*)item)->GetBaseItem() == 0x11)
        return 0;
    return backpack.Get()->ContainsItemOrFalse(item);
}

// FUNCTION: 0x0073F6D0
CCItem* Inventory::GetItemAtLocation(const ItemLocationKey& location)
{
    return backpack.Get()->GetItemAt(location);
}

// FUNCTION: 0x0073F710
ItemLocationKey Inventory::FindLocationFor(CCItem* item)
{
    if (item->plot != 0)
        return plotItems.Get()->FindLocationForOrInvalid(item);
    if (item->GetBaseItem() == 0x11)
        return ItemLocation::s_invalidLocation;
    return backpack.Get()->FindLocationForOrInvalid(item);
}

// FUNCTION: 0x0073F7A0
void Inventory::SaveEmpty(Gff4::BlockRef* saveStruct)
{
    backpack.Get()->SaveEmpty(saveStruct);
    plotItems.Get()->SaveEmpty(saveStruct);
    money.Get()->SaveEmpty(saveStruct);
}

// FUNCTION: 0x00740200
Inventory::~Inventory()
{
    delete backpack.Get();
    delete plotItems.Get();
    delete money.Get();
}

// FUNCTION: 0x00740530
void* Inventory::CreateIterator()
{
    std::vector<void*> items(0);
    backpack.Get()->AppendItemsTo(&items);
    plotItems.Get()->AppendItemsTo(&items);
    return new ListItemIteratorImpl(&items);
}

// FUNCTION: 0x007405E0
Inventory::Inventory(unsigned int ownerId, int arg2, int arg3)
    : ItemLocation(ownerId),
      backpack((Backpack*)0),
      plotItems((PlotItems*)0),
      money((Money*)0),
      craftingRecipes(RecipeArray(0))
{
    Inventory* self = this;
    self->backpack.Set(new Backpack(ownerId, arg2, arg3));
    self->plotItems.Set(new PlotItems(ownerId));
    self->money.Set(new Money(ownerId));
}

// FUNCTION: 0x00740790
void Inventory::Load(Gff4::BlockRef* saveStruct)
{
    backpack.Get()->Load(saveStruct);
    plotItems.Get()->Load(saveStruct);
    money.Get()->Load(saveStruct);
    if (saveStruct->HasField(0x3f63)) {
        Gff4::BlockRef list;
        saveStruct->GetStructFieldRef(&list, 0x3f63);
        if (list.block != 0) {
            RecipeArray* recipes = craftingRecipes.GetValueAddress();
            recipes->Clear(false);
            unsigned int count = list.GetListCount();
            unsigned int n = 0;
            if (count > 0) {
                do {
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
        RecipeArray* recipes = craftingRecipes.GetValueAddress();
        if (recipes->IndexOf(attr) == -1)
            recipes->push_back(attr);
    }
    craftingRecipes.NotifyObservers();
}

// FUNCTION: 0x0080CFB0
void __cdecl Inventory::DeclarePlotItemsField(void* a, void* b)
{
    ItemLocation::AddItemListToSchema((Gff4::Template*)a, (Gff4::RootedFile*)b, 0x3f53);
}
