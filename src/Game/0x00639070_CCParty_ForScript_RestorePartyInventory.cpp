#include "CCParty.h"
#include "CCPlaceable.h"
#include "Inventory.h"
#include "Backpack.h"
#include "ItemIteratorHandle.h"
#include "ItemMove.h"

extern unsigned int g_inventoryFlags;

namespace {
struct InventoryFlagsGuard {
    unsigned int saved;
    __forceinline InventoryFlagsGuard() : saved(g_inventoryFlags) { g_inventoryFlags |= 0x100; }
    inline ~InventoryFlagsGuard() { g_inventoryFlags = saved; }
};
}

static __forceinline ItemIteratorImpl* AsImpl(const ItemIteratorHandle& it)
{
    return reinterpret_cast<ItemIteratorImpl*>(it.handle);
}

static __forceinline bool IterIsValid(const ItemIteratorHandle& it)
{
    return it.handle != 0 && (unsigned char)AsImpl(it)->IsValid() != 0;
}

static __forceinline unsigned int IterCurrentId(const ItemIteratorHandle& it)
{
    return it.handle != 0 ? (unsigned int)AsImpl(it)->CurrentId() : 0xffffffff;
}

static __forceinline CCItem* IterCurrent(const ItemIteratorHandle& it)
{
    return it.handle != 0 ? AsImpl(it)->Current() : 0;
}

static __forceinline void IterNext(const ItemIteratorHandle& it)
{
    if (it.handle != 0)
        AsImpl(it)->Next();
}

// FUNCTION: 0x00639070
void CCParty::ForScript_RestorePartyInventory(CCPlaceable* storage)
{
    if (storage != 0) {
        SmartData::Attribute<ItemLocation*, SmartData::IndexedPointerMemberLookup>* srcAttr = &storage->inventory;
        ItemLocation* src = *srcAttr->GetValueAddress();
        Backpack* dst = *inventory->backpack.GetValueAddress();
        ECBase::ECDynArray<CCItem*> items(0);
        {
            ItemIteratorHandle it(reinterpret_cast<ItemContainer*>(src));
            while (IterIsValid(it)) {
                unsigned int key = IterCurrentId(it);
                if (storedItems.entries.find(key) != storedItems.entries.end()) {
                    unsigned int key2 = IterCurrentId(it);
                    if (storedItems.entries[key2].unk0 == CGameObject_data.Get()) {
                        CCItem* item = IterCurrent(it);
                        items.push_back(item);
                    }
                }
                IterNext(it);
            }
        }
        InventoryFlagsGuard guard;
        for (unsigned int i = 0; i < items.size(); ++i) {
            ItemLocation::MoveItemFindingPlace(items[i], dst);
        }
        srcAttr->NotifyObservers();
        inventory->backpack.NotifyObservers();
    }
}
