class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl() {}
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual bool IsValid() = 0;
    virtual void* Current() = 0;
    virtual int CurrentId() = 0;
    virtual void* CurrentLocation(void* outRecord) = 0;
};

class EquipmentItemIteratorImpl : public ItemIteratorImpl {
public:
    virtual ~EquipmentItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual bool IsValid();
    virtual void* Current();
    virtual int CurrentId();
    virtual void* CurrentLocation(void* outRecord);
    ItemIteratorImpl* liveSlots;
    ItemIteratorImpl* set0;
    ItemIteratorImpl* set1;
};

// FUNCTION: 0x00797240
int EquipmentItemIteratorImpl::CurrentId()
{
    ItemIteratorImpl* p = liveSlots;
    if (p != 0 && p->IsValid()) {
        p = liveSlots;
        if (p == 0) {
            return -1;
        }
        return p->CurrentId();
    }
    p = set0;
    if (p != 0 && p->IsValid()) {
        p = set0;
        if (p == 0) {
            return -1;
        }
        return p->CurrentId();
    }
    p = set1;
    if (p != 0 && p->IsValid()) {
        p = set1;
        if (p != 0) {
            return p->CurrentId();
        }
    }
    return -1;
}
