extern unsigned int g_inventoryFlags;

class ItemMove {
public:
    int pad0[0x18];
    ~ItemMove() throw();
};

class FlagGuard {
public:
    unsigned int saved;
    FlagGuard() : saved(g_inventoryFlags) { g_inventoryFlags = g_inventoryFlags | 0x46; }
    ~FlagGuard() { g_inventoryFlags = saved; }
};

class ItemLocation {
public:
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
    void* AddItemFindingPlace(void* out, void* item);
    int ownerId;
};

class ListItemLocation : public ItemLocation {
public:
    virtual void ReAddItem(void* item);
};

// FUNCTION: 0x007CA770
void ListItemLocation::ReAddItem(void* item)
{
    FlagGuard guard;
    int raw[0x18];
    ItemMove* move = (ItemMove*)raw;
    ((ItemLocation*)this)->Remove(move, item, -1);
    move->~ItemMove();
    ((ItemLocation*)this)->AddItemFindingPlace(move, item);
    move->~ItemMove();
}
