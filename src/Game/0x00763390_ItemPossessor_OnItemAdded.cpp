// Candidate for 0x00763390 ItemPossessor::OnItemAdded. Check: python tools/daocheck.py <this file>

class Stub {
public:
    void SetDword_0x8(int value);
};

class ItemPossessor {
public:
    virtual ~ItemPossessor();
    virtual void * FindItemByTag(void*tag) = 0;
    virtual void * TakeItemsByTag(void*outRecord, void*tag, int count);
    virtual int CountItemsByTag(void*tag);
    virtual void SendInventoryFullTelemetry(bool *added);
    virtual int unk14() = 0;
    virtual void * GetItemLocation() = 0;
    virtual void OnItemAdded(void*item);
    virtual void OnItemRemoved(void*item);
    void RaiseInventoryAddedEvent(void*item);
};

// FUNCTION: 0x00763390
void ItemPossessor::OnItemAdded(void*item)
{
    int value = unk14();
    Stub* s = (Stub*)((char*)item + 0x440);
    s->SetDword_0x8(value);
    RaiseInventoryAddedEvent(item);
}
