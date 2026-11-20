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
    static ItemMove MoveAllItems(ItemLocation* src, ItemLocation* dst);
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
    ItemMove MoveAllItemsIn(unsigned int sourceId);
};

class CClientExoApp {
public:
    ItemPossessor * GetItemPossessorById(unsigned int id);
};

extern CClientExoApp * g_clientExoApp;

// FUNCTION: 0x00763570
ItemMove ItemPossessor::MoveAllItemsIn(unsigned int sourceId)
{
    ItemPossessor * src = g_clientExoApp->GetItemPossessorById(sourceId);
    ItemLocation * srcLoc;
    if (src != 0) {
        srcLoc = src->GetItemLocation();
    } else {
        srcLoc = 0;
    }
    ItemLocation * dstLoc = GetItemLocation();
    ItemMove result;
    if (srcLoc != 0 && dstLoc != 0) {
        result = ItemLocation::MoveAllItems(srcLoc, dstLoc);
    }
    return result;
}
