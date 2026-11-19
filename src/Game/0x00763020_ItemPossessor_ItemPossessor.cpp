// Candidate for 0x00763020 ItemPossessor::ItemPossessor. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ItemPossessor {
public:
    virtual ~ItemPossessor();
    virtual void * FindItemByTag(void*tag) = 0;
    virtual void * TakeItemsByTag(void*outRecord, void*tag, int count);
    virtual int CountItemsByTag(void*tag);
    virtual void SendInventoryFullTelemetry(bool *added);
    virtual int unk14() = 0;
    virtual void * GetItemLocation() = 0;
    virtual void OnItemAdded();
    virtual void OnItemRemoved(void*item);
    ItemPossessor();
};

// FUNCTION: 0x00763020
ItemPossessor::ItemPossessor()
{
}
