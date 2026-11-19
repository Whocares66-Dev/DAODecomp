class ItemMove {
public:
    ItemMove();
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void unk4();
    virtual void unk8();
    virtual ItemMove TakeByTag(void* tag, int count);
};

class ItemPossessor {
public:
    virtual ~ItemPossessor();
    virtual void * FindItemByTag(void*tag) = 0;
    virtual ItemMove TakeItemsByTag(void*tag, int count);
    virtual int CountItemsByTag(void*tag);
    virtual void SendInventoryFullTelemetry(bool *added);
    virtual int unk14() = 0;
    virtual ItemLocation * GetItemLocation() = 0;
    virtual void OnItemAdded(void*item);
    virtual void OnItemRemoved(void*item);
};

// FUNCTION: 0x00763070
ItemMove ItemPossessor::TakeItemsByTag(void* tag, int count)
{
    volatile int guard = 0;
    if (GetItemLocation() != 0) {
        ItemLocation* loc = GetItemLocation();
        return loc->TakeByTag(tag, count);
    }
    return ItemMove();
}
