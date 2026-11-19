// Candidate for 0x0080D390 EquipmentSet::EquipmentSet. Check: python tools/daocheck.py <this file>

namespace std {
template <class K, class V> struct map {
    V& operator[](const K&);
    ~map();
};
}

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add();
    virtual void * Remove(void*outRecord, void*item, int count);
    virtual void * RemoveByTag(void*outRecord, void*tag, int count);
    virtual void SaveItemList(void*structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void*save_struct, unsigned int field_id);
    virtual void LoadItemList(void*structReader, unsigned int listId);
    virtual void vf1C();
    virtual int SameKey(void* a, void* b);
    virtual int GetItemByIndex(unsigned int slot);
    virtual void ReAddItem(void* item);
    virtual int GetSortMode();
    virtual bool CanAdd(void*item, void*location);
    virtual bool CanRemove(void*item);
    virtual void SetItemAt(unsigned int itemId, void* position);
    virtual int RemoveItem(unsigned int itemId);
    virtual int GetItemCount();
    virtual bool ContainsItem(unsigned int itemId);
    virtual int GetItemAt(void* location);
    virtual int FindItemLocation(void* out, unsigned int itemId);
    virtual void FindLocationFor(void* out, int arg2);
    virtual void OnItemAdded();
    virtual void OnItemRemoved();
    virtual void* CreateIterator();
    virtual void * PositionToLocation(void*outLocation, void*positionIn);
    virtual void * LocationToPosition(void*outVector, void*locationIn);
    unsigned int ownerId;
};

class SlotItemLocation : public ItemLocation {
public:
    SlotItemLocation(void* owner, unsigned int invalidSlot);
    virtual ~SlotItemLocation();
    virtual void vf1C();
    virtual int SameKey(void* a, void* b);
    virtual int GetItemByIndex(unsigned int slot);
    virtual bool CanAdd(void* item, void* location);
    virtual bool CanRemove(void*item);
    virtual void SetItemAt(unsigned int itemId, void* position);
    virtual int RemoveItem(unsigned int itemId);
    virtual int GetItemCount();
    virtual bool ContainsItem(unsigned int itemId);
    virtual int GetItemAt(void* location);
    virtual int FindItemLocation(void* out, unsigned int itemId);
    virtual void FindLocationFor(void* out, int arg2);
    virtual void* CreateIterator();
    virtual void * PositionToLocation(void*outRecord, void*position);
    virtual void * LocationToPosition(void*outPosition, void*record);
    int AddSlot(unsigned int slot);
    std::map<unsigned int, void*> slots;
    unsigned int noSlot;
};

class EquipmentSet : public SlotItemLocation {
public:
    EquipmentSet();
    virtual ~EquipmentSet();
};

// FUNCTION: 0x0080D390
EquipmentSet::EquipmentSet()
    : SlotItemLocation((void*)-1, 0xff)
{
    AddSlot(0);
    AddSlot(1);
    AddSlot(2);
}
