// Candidate for 0x0080D0A0 PlotItems::PlotItems.

namespace std {
template <class T>
struct vector {
    void push_back(const T& v);
};
}

class ItemLocation {
public:
    ItemLocation(unsigned int owner);
    virtual ~ItemLocation();
    virtual void Add(void* a, void* b);
    virtual void* Remove(void* outRecord, void* item, int count);
    virtual void* RemoveByTag(void* outRecord, void* tag, int count);
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void* save_struct, unsigned int field_id);
    virtual void LoadItemList(void* structReader, unsigned int listId);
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
    virtual void OnItemAdded(void* a);
    virtual void OnItemRemoved(void* a);
    virtual void* CreateIterator();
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
    char pad[0x40];
};

class DirtyFlaggable {
public:
    DirtyFlaggable() : dirty(false) { s_registry.push_back(this); }
    virtual ~DirtyFlaggable();
    virtual void vf04();
    static std::vector<DirtyFlaggable*> s_registry;
    bool dirty;
};

class PlotItems : public ListItemLocation, public DirtyFlaggable {
public:
    PlotItems(unsigned int owner);
    virtual void Save(void* saveStruct);
    virtual void SaveEmpty(void* saveStruct);
    virtual void Load(void* saveStruct);
    virtual ~PlotItems();
    virtual void OnItemAdded(void* a);
    virtual void OnItemRemoved(void* a);
};

// FUNCTION: 0x0080D0A0
PlotItems::PlotItems(unsigned int owner) : ListItemLocation(owner)
{
}
