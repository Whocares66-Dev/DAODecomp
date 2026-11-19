extern unsigned int g_inventoryFlags;

struct ItemLocationKey {
    unsigned int f[6];
};

struct LocationScratch {
    unsigned int tag;
    ItemLocationKey key;
};

struct InventoryFlagGuard {
    unsigned int saved;
    InventoryFlagGuard(unsigned int bits) {
        saved = g_inventoryFlags;
        g_inventoryFlags = g_inventoryFlags | bits;
    }
    ~InventoryFlagGuard() {
        g_inventoryFlags = saved;
    }
};

struct ItemMove {
    ItemMove();
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add(void* out, void* item, void* location);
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

    void* FindLocationForOrInvalid(void* out, void* item);
    void* AddItemFindingPlace(void* out, void* item);
};

// FUNCTION: 0x00761940
void* ItemLocation::AddItemFindingPlace(void* out, void* item)
{
    LocationScratch local;
    local.tag = 0;
    if (item != 0) {
        InventoryFlagGuard guard(8);
        this->Add(out, item, FindLocationForOrInvalid(&local.key, item));
    } else {
        ((ItemMove*)out)->ItemMove::ItemMove();
    }
    return out;
}
