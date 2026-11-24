#include "ItemIteratorHandle.h"  // first: its iterator interface still names the key type ItemLocation
#include "ItemMove.h"
#include "CCItem.h"

// The exe calls push_back out of line (one folded body for pointer elements).
namespace std {
template<> void vector<CCItem*>::push_back(CCItem* const& value);
}

class ItemIteratorOperations : public ItemIterator {
public:
    virtual void Advance();
    virtual void Slot8();
    virtual bool IsValid();
    virtual CCItem* Current();
};

__forceinline bool IteratorValid(ItemIteratorHandle& it) {
    return it.handle != 0 && static_cast<ItemIteratorOperations*>(it.handle)->IsValid();
}
__forceinline CCItem* IteratorCurrent(ItemIteratorHandle& it) {
    return it.handle ? static_cast<ItemIteratorOperations*>(it.handle)->Current() : 0;
}
__forceinline void IteratorNext(ItemIteratorHandle& it) {
    if (it.handle) static_cast<ItemIteratorOperations*>(it.handle)->Advance();
}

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
