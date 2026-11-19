// Candidate for 0x007633C0 ItemPossessor::OnItemRemoved. Check: python tools/daocheck.py <this file>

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
    virtual void OnItemAdded();
    virtual void OnItemRemoved(void*item);
    void RaiseInventoryRemovedEvent(void*item);
};

// FUNCTION: 0x007633C0
void ItemPossessor::OnItemRemoved(void*item)
{
    Stub* s = (Stub*)((char*)item + 0x440);
    s->SetDword_0x8(-1);
    RaiseInventoryRemovedEvent(item);
}
