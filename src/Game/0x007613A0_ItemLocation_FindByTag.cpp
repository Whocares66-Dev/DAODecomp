#include "ECBase/ECString.h"
#include "ItemIteratorHandle.h"

// The concrete iterators extend the shared destructor-only interface.
class LocationItemIterator : public ItemIterator {
public:
    virtual void Advance();
    virtual void vf08();
    virtual bool HasCurrent();
    virtual void* Current();
};

__forceinline bool IteratorValid(ItemIteratorHandle& h) {
    return h.handle && static_cast<LocationItemIterator*>(h.handle)->HasCurrent();
}
__forceinline void* IteratorCurrent(ItemIteratorHandle& h) {
    return h.handle ? static_cast<LocationItemIterator*>(h.handle)->Current() : 0;
}
__forceinline void IteratorNext(ItemIteratorHandle& h) {
    if (h.handle) static_cast<LocationItemIterator*>(h.handle)->Advance();
}

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add(void* a, void* b);
    virtual void* Remove(void* outRecord, void* item, int count);
    virtual void* RemoveByTag(void* outRecord, void* tag, int count);
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void* save_struct, unsigned int field_id);
    virtual void LoadItemList(void* structReader, unsigned int listId);
    virtual void vf1C() = 0;
    virtual void SameKey() = 0;
    virtual unsigned int GetItemByIndex(unsigned int index) = 0;
    virtual void ReAddItem(void* item);
    virtual int GetSortMode();
    virtual bool CanAdd(void* item, void* location);
    virtual bool CanRemove(void* item);
    virtual void InsertItem(void* item, void* location) = 0;
    virtual void RemoveItem(void* item) = 0;
    virtual int GetItemCount() = 0;
    virtual bool ContainsItem(unsigned int itemId) = 0;
    virtual void* GetItemAtLocation(void* location) = 0;
    virtual void* FindItemLocation(void* out, void* item) = 0;
    virtual void* FindLocationFor(void* outLocation, void* item) = 0;
    virtual void OnItemAdded();
    virtual void OnItemRemoved();
    virtual void* CreateIterator() = 0;
    virtual void* PositionToLocation(void* outLocation, void* positionIn);
    virtual void* LocationToPosition(void* outVector, void* locationIn);
    unsigned int ownerId;

    void* FindByTag(void* tag);
};

// FUNCTION: 0x007613A0
void* ItemLocation::FindByTag(void* tag)
{
    ItemIteratorHandle handle(reinterpret_cast<ItemContainer*>(this));
    while (IteratorValid(handle)) {
        void* item = IteratorCurrent(handle);
        if (item && ((ECBase::ECString*)((char*)item + 0xb8))->operator==(*(const ECBase::ECString*)tag))
            return item;
        IteratorNext(handle);
    }
    return 0;
}
