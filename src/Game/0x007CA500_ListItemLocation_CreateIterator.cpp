void* operator_new(unsigned int size);

class ListItemIteratorImpl {
public:
    int pad0[6];
    ListItemIteratorImpl(void* itemVector);
};

class ListItemLocation {
public:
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
    int ownerId;
    int items[4];
};

// FUNCTION: 0x007CA500
void* ListItemLocation::CreateIterator()
{
    return new ListItemIteratorImpl(&items);
}
