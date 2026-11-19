namespace std {
struct _Tree {
    _Tree(const _Tree& right);
    char pad0[0xc];
};
template <class K, class V> struct map : public _Tree {
    map(const map& right) : _Tree(right), unkC(right.unkC), unk10(right.unk10) {}
    ~map();
    int unkC;
    int unk10;
};
}

class ItemLocation {
public:
    ItemLocation(const ItemLocation& o) : ownerId(o.ownerId) {}
    virtual ~ItemLocation();
    virtual void Add();
    virtual void * Remove(void*outRecord, void*item, int count);
    virtual void * RemoveByTag(void*outRecord, void*tag, int count);
    virtual void SaveItemList(void*structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void*save_struct, unsigned int field_id);
    virtual void LoadItemList(void*structReader, unsigned int listId);
    virtual void vf1C() = 0;
    virtual int SameKey(void* a, void* b) = 0;
    virtual int GetItemByIndex(unsigned int slot) = 0;
    virtual void ReAddItem(void* item);
    virtual int GetSortMode();
    virtual bool CanAdd(void*item, void*location);
    virtual bool CanRemove(void*item);
    virtual void SetItemAt(unsigned int itemId, void* position) = 0;
    virtual int RemoveItem(unsigned int itemId) = 0;
    virtual int GetItemCount() = 0;
    virtual bool ContainsItem(unsigned int itemId) = 0;
    virtual int GetItemAt(void* location) = 0;
    virtual int FindItemLocation(void* out, unsigned int itemId) = 0;
    virtual void FindLocationFor(void* out, int arg2) = 0;
    virtual void OnItemAdded();
    virtual void OnItemRemoved();
    virtual void* CreateIterator() = 0;
    virtual void * PositionToLocation(void*outLocation, void*positionIn);
    virtual void * LocationToPosition(void*outVector, void*locationIn);
    unsigned int ownerId;
};

class SlotItemLocation : public ItemLocation {
public:
    SlotItemLocation(const SlotItemLocation& source);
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
    std::map<unsigned int, void*> slots;
    unsigned int noSlot;
};

// FUNCTION: 0x00798410
SlotItemLocation::SlotItemLocation(const SlotItemLocation& source)
    : ItemLocation(source), slots(source.slots), noSlot(source.noSlot)
{
}
