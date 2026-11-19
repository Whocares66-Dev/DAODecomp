namespace Core {
class VectorRegistry {
public:
    void VectorRemoveValue(void* const& value) throw();
};
}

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
    int ownerId;
};

class ListItemLocation : public ItemLocation {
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
    int pad_items[(0x48 - 0x8) / 4];
};

class DirtyFlaggable {
public:
    static Core::VectorRegistry s_registry;
    virtual ~DirtyFlaggable() { void* self = this; s_registry.VectorRemoveValue(self); }
    virtual void vf04();
};

class PlotItems : public ListItemLocation, public DirtyFlaggable {
public:
    virtual void Save(void* saveStruct);
    virtual void SaveEmpty(void* saveStruct);
    virtual void Load(void* saveStruct);
    virtual ~PlotItems();
    virtual void OnItemAdded();
    virtual void OnItemRemoved();
};

// FUNCTION: 0x0080D030
PlotItems::~PlotItems()
{

}
