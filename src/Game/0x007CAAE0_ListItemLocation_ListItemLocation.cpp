namespace SmartData {
class Attribute {
public:
    Attribute(const int& v);
    int pad[3];
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    ECDynArray(unsigned int count);
    int pad[4];
};
}

class CCItem;

class ItemLocation {
public:
    ItemLocation(unsigned int ownerId);
    virtual ~ItemLocation();
    virtual void Add();
    virtual void* Remove(void* outRecord, void* item, int count);
    virtual void* RemoveByTag(void* outRecord, void* tag, int count);
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void* save_struct, unsigned int field_id);
    virtual void LoadItemList(void* structReader, unsigned int listId);
    virtual void vf1C() = 0;
    virtual bool SameKey(int* a, int* b) = 0;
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
    int ownerId;
};

class ListItemLocation : public ItemLocation {
public:
    ListItemLocation(unsigned int owner);
    virtual ~ListItemLocation();
    virtual void SaveItemList(void* blockRef, unsigned int arg);
    virtual void LoadItemList(void* blockRef, unsigned int arg);
    virtual void vf1C();
    virtual bool SameKey(int* a, int* b);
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
    ECBase::ECDynArray<CCItem*> items;   // +0x08
    int itemCountRaw[4];                 // +0x18 SmartData::Attribute itemCount
    int maxItemsRaw[4];                  // +0x28 SmartData::Attribute maxItems
    int sortModeRaw[4];                  // +0x38 SmartData::Attribute sortMode
};

// FUNCTION: 0x007CAAE0
ListItemLocation::ListItemLocation(unsigned int owner) : ItemLocation(owner), items(0)
{
    int tmp = 0;
    ((SmartData::Attribute*)itemCountRaw)->SmartData::Attribute::Attribute(tmp);
    tmp = 0x60;
    ((SmartData::Attribute*)maxItemsRaw)->SmartData::Attribute::Attribute(tmp);
    tmp = 0;
    ((SmartData::Attribute*)sortModeRaw)->SmartData::Attribute::Attribute(tmp);
}
