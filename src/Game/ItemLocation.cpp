#include "ItemLocation.h"
#include "ItemIteratorHandle.h"
#include "ItemMove.h"
#include "CCItem.h"
#include <string.h>
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include <ItemMove.h>
#include <CCItem.h>
#include "ItemIteratorHandle.h" // first: its iterator interface still names the key type ItemLocation
#include "CResGFF.h"
#include "ItemLocationKey.h"

namespace Gff4 {
class BlockRef {
public:
    int unk0;
    void GetStructListField(void* out, unsigned int id);
    void ResizeList(unsigned int count);
};
}

#define LOCSTRING_DTOR

extern unsigned int g_inventoryFlags;

class Item;

class DroppableItemIterator : public ItemIterator
{
public:
    virtual void Advance();
    virtual void vf08();
    virtual bool IsValid();
    virtual Item* Current();
};

__forceinline bool Valid(const ItemIteratorHandle& it)
{
    return it.handle && static_cast<DroppableItemIterator*>(it.handle)->IsValid();
}

__forceinline Item* Cur(const ItemIteratorHandle& it)
{
    return it.handle ? static_cast<DroppableItemIterator*>(it.handle)->Current() : 0;
}

__forceinline void Next(const ItemIteratorHandle& it)
{
    if (it.handle)
        static_cast<DroppableItemIterator*>(it.handle)->Advance();
}

class Item
{
public:
    char pad0[0x4b0];
    bool unk4B0;
};

struct InventoryFlagGuard {
    unsigned int saved;
    InventoryFlagGuard(unsigned int bits)
    {
        saved = g_inventoryFlags;
        g_inventoryFlags = g_inventoryFlags | bits;
    }
    ~InventoryFlagGuard() { g_inventoryFlags = saved; }
};

__forceinline void AddListField(Gff4::Template* schema, Gff4::RootedFile* file, Gff4::Template* t, unsigned int id)
{
    typedef void (Gff4::Template::*AddFieldFn)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*AddWordFn)(unsigned int, Gff4::TypeWord);
    AddFieldFn add = &Gff4::Template::AddField;
    (schema->*reinterpret_cast<AddWordFn>(add))(id, file->AddTemplate(t) | 0xc0000000);
}

namespace std
{
template <> unsigned int vector<unsigned int>::size() const;
}

namespace std
{
template <> bool vector<void*>::empty() const;
}

namespace std
{
template <> void vector<CCItem*>::push_back(CCItem* const& value);
}

class ItemIteratorOperations : public ItemIterator
{
public:
    virtual void Advance();
    virtual void Slot8();
    virtual bool IsValid();
    virtual CCItem* Current();
};

__forceinline bool IteratorValid(ItemIteratorHandle& it)
{
    return it.handle != 0 && static_cast<ItemIteratorOperations*>(it.handle)->IsValid();
}

__forceinline CCItem* IteratorCurrent(ItemIteratorHandle& it)
{
    return it.handle ? static_cast<ItemIteratorOperations*>(it.handle)->Current() : 0;
}

__forceinline void IteratorNext(ItemIteratorHandle& it)
{
    if (it.handle)
        static_cast<ItemIteratorOperations*>(it.handle)->Advance();
}

// From src/Game/0x00761170_ItemLocation_ItemLocation.cpp

// FUNCTION: 0x00761170
ItemLocation::ItemLocation(unsigned int ownerId)
    : ownerId(ownerId)
{
}

// From src/Game/0x00761190_ItemLocation_ItemLocation.cpp
// FUNCTION: 0x00761190
ItemLocation::~ItemLocation() { }

// From src/Game/0x007611A0_ItemLocation_CanAddChecked.cpp
// FUNCTION: 0x007611A0
bool ItemLocation::CanAddChecked(CCItem* item, const ItemLocationKey& location)
{
    if (g_inventoryFlags & 0x100) {
        return true;
    }
    return item && CanAdd(item, location);
}

// From src/Game/0x007611E0_ItemLocation_CanRemoveChecked.cpp
// FUNCTION: 0x007611E0
bool ItemLocation::CanRemoveChecked(CCItem* item)
{
    if (g_inventoryFlags & 0x100) {
        return true;
    }
    return item && CanRemove(item);
}

// From src/Game/0x007612A0_ItemLocation_CanAdd.cpp
// FUNCTION: 0x007612A0
bool ItemLocation::CanAdd(CCItem* item, const ItemLocationKey& location)
{
    return item != 0;
}

// From src/Game/0x007612B0_ItemLocation_CanRemove.cpp
// FUNCTION: 0x007612B0
bool ItemLocation::CanRemove(CCItem* item)
{
    return item != 0;
}

// From src/Game/0x007614B0_ItemLocation_MakeAllItemsDroppable.cpp
// FUNCTION: 0x007614B0
void ItemLocation::MakeAllItemsDroppable(int unused)
{
    ItemIteratorHandle it(reinterpret_cast<ItemContainer*>(this));
    for (; Valid(it); Next(it)) {
        if (Cur(it))
            Cur(it)->unk4B0 = true;
    }
}

// From src/Game/0x00761560_ItemLocation_PositionToLocation.cpp
// FUNCTION: 0x00761560
ItemLocationKey ItemLocation::PositionToLocation(void* positionIn)
{
    return s_invalidLocation;
}

// From src/Game/0x00761940_ItemLocation_AddItemFindingPlace.cpp
// FUNCTION: 0x00761940
ItemMove ItemLocation::AddItemFindingPlace(CCItem* item)
{
    if (item != 0) {
        InventoryFlagGuard guard(8);
        return Add(item, FindLocationForOrInvalid(item));
    }
    return ItemMove();
}

// From src/Game/0x00761EC0_ItemLocation_LoadItemsFromTemplate.cpp
// FUNCTION: 0x00761EC0
void ItemLocation::LoadItemsFromTemplate(void* gff_struct, int template_index)
{
    CResGFF* gff = (CResGFF*)gff_struct;
    char list[20];
    unsigned int elem;

    if (gff->GetList(list, (unsigned int*)template_index, "ItemList") == 1) {
        unsigned int index = 0;
        if (gff->GetListCount(list) > 0) {
            do {
                gff->GetListElement(&elem, list, index);
                CCItem* item = new CCItem(-1, 0);
                if (item != 0) {
                    if (!item->LoadFromListEntry(gff, &elem)) {
                        delete item;
                    } else {
                        AddItemFindingPlace(item);
                    }
                }
                index = index + 1;
            } while (index < gff->GetListCount(list));
        }
    }
}

// From src/Game/0x00762010_ItemLocation_TryAddItem.cpp
// FUNCTION: 0x00762010
ItemMove __cdecl ItemLocation::TryAddItem(CCItem* item, ItemLocation* dest, const ItemLocationKey& location)
{
    ItemMove result;
    result.item = item;
    if (item != 0 && dest != 0 && dest->CanAddChecked(item, location)) {
        result = dest->Add(item, location);
        if (!result.success)
            result.displaced.push_back(result.item);
    }
    return result;
}

// From src/Game/0x00762100_ItemLocation_RemoveItemFromItsLocation.cpp
// FUNCTION: 0x00762100
ItemMove ItemLocation::RemoveItemFromItsLocation(CCItem* item, int count)
{
    ItemMove result;
    result.item = item;
    if (item != 0) {
        ItemLocation* loc = item->location;
        if (loc != 0) {
            if (loc->CanRemoveChecked(item)) {
                result = loc->Remove(item, count);
            }
        } else {
            result.success = 1;
            result.item = item;
        }
    }
    return result;
}

// From src/Game/0x00762610_ItemLocation_AddItemListToSchema.cpp
// FUNCTION: 0x00762610
void ItemLocation::AddItemListToSchema(Gff4::Template* schema, Gff4::RootedFile* file, unsigned int id)
{
    Gff4::Template t(0x314c5449);
    CCItem::SaveSchema(&t, file);
    AddListField(schema, file, &t, id);
}

// From src/Game/0x00762990_ItemLocation_MoveItemTo.cpp
// FUNCTION: 0x00762990
ItemMove ItemLocation::MoveItemTo(CCItem* item, ItemLocation* location, const ItemLocationKey* requestedKey)
{
    ItemMove move;
    move.item = item;
    if (item && location) {
        if (item->location == location && location->SameKey(location->FindItemLocationOrInvalid(item), *requestedKey)) {
            move.item = item;
            move.success = 1;
            return move;
        }
        bool canRemove = !item->location || item->location->CanRemoveChecked(item);
        const ItemLocationKey* key = static_cast<const ItemLocationKey* volatile&>(requestedKey);
        bool canAdd = location->CanAddChecked(item, *key);
        if (canRemove && canAdd) {
            ItemMove removed = RemoveItemFromItsLocation(item, -1);
            if (removed.success)
                move = TryAddItem(removed.item, location, *key);
        }
    }
    return move;
}

// From src/Game/0x00762D60_ItemLocation_MoveItemList.cpp
// FUNCTION: 0x00762D60
ItemMove ItemLocation::MoveItemList(ECBase::ECDynArray<CCItem*>& list, ItemLocation* dest)
{
    ItemMove result;
    result.success = 1;
    for (unsigned int i = 0; i < reinterpret_cast<std::vector<unsigned int>&>(list).size(); ++i) {
        ItemMove local = ItemLocation::MoveItemFindingPlace(list[i], dest);
        if (!local.success) {
            result.success = 0;
        }
        if (!reinterpret_cast<std::vector<void*>&>(local.displaced).empty()) {
            result.displaced.append(&local.displaced);
        }
    }
    return result;
}

// From src/Game/0x00762E90_ItemLocation_MoveAllItems.cpp
// FUNCTION: 0x00762E90
ItemMove ItemLocation::MoveAllItems(ItemLocation* src, ItemLocation* dest)
{
    CCItem* item;
    if (src == 0 || dest == 0)
        return ItemMove();
    ECBase::ECDynArray<CCItem*> items(0);
    items.ReserveIfAboveSize(src->ItemLocation::GetItemCount());
    {
        ItemIteratorHandle it(reinterpret_cast<ItemContainer*>(src));
        for (; IteratorValid(it); IteratorNext(it)) {
            item = IteratorCurrent(it);
            items.push_back(item);
        }
    }
    return MoveItemList(items, dest);
}

// From src/Game/0x00761470_ItemLocation_SaveEmptyItemList.cpp
// FUNCTION: 0x00761470
void ItemLocation::SaveEmptyItemList(void* save_struct, unsigned int field_id)
{
    int local[3];
    Gff4::BlockRef* ref = (Gff4::BlockRef*)save_struct;
    if (ref->unk0 != 0) {
        ref->GetStructListField(&local[0], field_id);
        if (local[0] != 0) {
            ((Gff4::BlockRef*)local)->ResizeList(0);
        }
    }
}
