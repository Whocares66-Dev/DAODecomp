// Complete the static operation declarations without changing the header layout.
#define MoveItemFindingPlace(item, dest) MoveItemFindingPlace(item, dest); \
    static ItemMove MoveItemList(std::vector<void*>& items, int count)
#include "ItemMove.h"
#undef MoveItemFindingPlace
#include "ItemIteratorHandle.h"

class ItemIteratorOperations : public ItemIterator {
public:
    virtual void Advance();
    virtual void Slot8();
    virtual bool IsValid();
    virtual void* Current();
};

class ItemVectorOperations : public std::vector<void*> {
public:
    void ReserveIfAboveSize(unsigned int n);
    void push_back(void* const& value);
};

class ItemLocationOperations : public ItemLocation {
public:
    virtual ~ItemLocationOperations();
    virtual int GetItemCount() = 0;
    static ItemMove MoveAllItems(ItemLocationOperations* src, int count);
};

__forceinline bool IteratorValid(ItemIteratorHandle& it) {
    return it.handle != 0 && static_cast<ItemIteratorOperations*>(it.handle)->IsValid();
}
__forceinline void* IteratorCurrent(ItemIteratorHandle& it) {
    return it.handle ? static_cast<ItemIteratorOperations*>(it.handle)->Current() : 0;
}
__forceinline void IteratorNext(ItemIteratorHandle& it) {
    if (it.handle) static_cast<ItemIteratorOperations*>(it.handle)->Advance();
}

// FUNCTION: 0x00762E90
ItemMove ItemLocationOperations::MoveAllItems(ItemLocationOperations* src, int count)
{
    void* item;
    if (src == 0 || count == 0)
        return ItemMove();
    std::vector<void*> items(0);
    static_cast<ItemVectorOperations&>(items).ReserveIfAboveSize(src->ItemLocationOperations::GetItemCount());
    {
        ItemIteratorHandle it(reinterpret_cast<ItemContainer*>(src));
        for (; IteratorValid(it); IteratorNext(it)) {
            item = IteratorCurrent(it);
            static_cast<ItemVectorOperations&>(items).push_back(item);
        }
    }
    return MoveItemList(items, count);
}
