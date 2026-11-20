class ItemMove {
public:
    char pad[0x60];
    ItemMove();
    ~ItemMove();
    ItemMove& operator=(const ItemMove& other);
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    static ItemMove MoveItemList(void* items, ItemLocation* loc);
};

class ItemPossessor {
public:
    virtual ~ItemPossessor();
    virtual void * FindItemByTag(void*tag) = 0;
    virtual void * TakeItemsByTag(void*outRecord, void*tag, int count);
    virtual int CountItemsByTag(void*tag);
    virtual void SendInventoryFullTelemetry(bool *added);
    virtual int unk14() = 0;
    virtual ItemLocation * GetItemLocation() = 0;
    virtual void OnItemAdded(void*item);
    virtual void OnItemRemoved(void*item);
    ItemMove MoveItemListIn(void* items);
};

// FUNCTION: 0x007634B0
ItemMove ItemPossessor::MoveItemListIn(void* items)
{
    ItemMove r;
    ItemLocation* loc = GetItemLocation();
    if (loc != 0) {
        r = ItemLocation::MoveItemList(items, loc);
    }
    return r;
}
