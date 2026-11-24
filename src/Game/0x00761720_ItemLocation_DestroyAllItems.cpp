#include "ItemIteratorHandle.h"  // first: its iterator interface still names the key type ItemLocation
#include "ItemMove.h"
#include "CCItem.h"

class Item {
public:
    virtual ~Item();
};

// The iterator header exposes only the common destructor slot.
class ItemIteratorAccess : public ItemIterator {
public:
    virtual void Advance();
    virtual void vf08();
    virtual bool IsValid();
    virtual Item* Current();
};

__forceinline bool Valid(ItemIteratorHandle& it) {
    return it.handle != 0 && static_cast<ItemIteratorAccess*>(it.handle)->IsValid();
}
__forceinline Item* Cur(ItemIteratorHandle& it) {
    return it.handle ? static_cast<ItemIteratorAccess*>(it.handle)->Current() : 0;
}
__forceinline void Next(ItemIteratorHandle& it) {
    if (it.handle) static_cast<ItemIteratorAccess*>(it.handle)->Advance();
}

// FUNCTION: 0x00761720
void ItemLocation::DestroyAllItems()
{
    ItemIteratorHandle it(reinterpret_cast<ItemContainer*>(this));
    for (; Valid(it); Next(it)) {
        Item* item = Cur(it);
        if (item != 0) {
            if (Remove((CCItem*)item, -1).success)
                delete item;
        }
    }
}
