class ItemLocation {
public:
    int CountByTag(void* tag);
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
};

// FUNCTION: 0x007630D0
int ItemPossessor::CountItemsByTag(void* tag)
{
    if (GetItemLocation() != 0) {
        ItemLocation* loc = GetItemLocation();
        return loc->CountByTag(tag);
    }
    return 0;
}
