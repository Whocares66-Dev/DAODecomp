#include "ItemIteratorHandle.h"

class Item;
// Iterator operations beyond the base lifetime interface.
class DroppableItemIterator : public ItemIterator {
public:
    virtual void Advance();
    virtual void vf08();
    virtual bool IsValid();
    virtual Item* Current();
};
__forceinline bool Valid(const ItemIteratorHandle& it) {
    return it.handle && static_cast<DroppableItemIterator*>(it.handle)->IsValid();
}
__forceinline Item* Cur(const ItemIteratorHandle& it) {
    return it.handle ? static_cast<DroppableItemIterator*>(it.handle)->Current() : 0;
}
__forceinline void Next(const ItemIteratorHandle& it) {
    if (it.handle) static_cast<DroppableItemIterator*>(it.handle)->Advance();
}
class Item {
public:
    char pad0[0x4b0];
    bool unk4B0;
};
class ItemLocation {
public:
    void MakeAllItemsDroppable(int unused);
};
// FUNCTION: 0x007614B0
void ItemLocation::MakeAllItemsDroppable(int unused)
{
    ItemIteratorHandle it(reinterpret_cast<ItemContainer*>(this));
    for (; Valid(it); Next(it)) {
        if (Cur(it))
            Cur(it)->unk4B0 = true;
    }
}
