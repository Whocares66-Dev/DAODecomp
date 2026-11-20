#include <intrin.h>
class ItemContainer;

class ItemIterator {
public:
    virtual ~ItemIterator();
    virtual void Next();
    virtual void vf08();
    virtual bool HasMore();
    virtual void* Current();
};

class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemContainer* container);
    ~ItemIteratorHandle();
    ItemIterator* cursor;
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add();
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
    virtual void* GetItemAt(void* location) = 0;
    virtual void* FindItemLocation(void* out, void* item) = 0;
    virtual void* FindLocationFor(void* outLocation, void* item) = 0;
    virtual void OnItemAdded();
    virtual void OnItemRemoved();
    virtual void* CreateIterator() = 0;
    virtual void* PositionToLocation(void* outLocation, void* positionIn);
    virtual void* LocationToPosition(void* outVector, void* locationIn);
    unsigned int ownerId;
};

class ListItemLocation : public ItemLocation {
public:
    ListItemLocation(unsigned int owner);
    virtual ~ListItemLocation();
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void LoadItemList(void* structReader, unsigned int listId);
    virtual void vf1C();
    virtual void SameKey();
    virtual unsigned int GetItemByIndex(unsigned int index);
    virtual void ReAddItem(void* item);
    virtual int GetSortMode();
    virtual bool CanAdd(void* item, void* location);
    virtual bool CanRemove(void* item);
    virtual void InsertItem(void* item, void* location);
    virtual void RemoveItem(void* item);
    virtual int GetItemCount();
    virtual bool ContainsItem(unsigned int itemId);
    virtual void* GetItemAt(void* location);
    virtual void* FindItemLocation(void* out, void* item);
    virtual void* FindLocationFor(void* outLocation, void* item);
    virtual void* CreateIterator();
    virtual void* PositionToLocation(void* outLocation, void* position);
    virtual void* LocationToPosition(void* outPosition, void* location);
    int pad0[0x10];
};

class DirtyFlaggable {
public:
    virtual ~DirtyFlaggable();
    virtual void vf04();
};

class ItemRepository : public ListItemLocation, public DirtyFlaggable {
public:
    ItemRepository(unsigned int owner);
    virtual ~ItemRepository();
    virtual void OnItemAdded();
    virtual void OnItemRemoved();
    int CountItemsIf(bool (*predicate)(void*));
};

// FUNCTION: 0x0069FA00
int ItemRepository::CountItemsIf(bool (*predicate)(void*)) {
 int count=0;
 ItemIteratorHandle handle(reinterpret_cast<ItemContainer*>(this));

while (handle.cursor ? handle.cursor->HasMore() : false) { if (!handle.cursor) break; void* item=handle.cursor->Current(); if(item && predicate(item)) ++count; if (!handle.cursor) break; handle.cursor->Next(); }
 return count;
}
