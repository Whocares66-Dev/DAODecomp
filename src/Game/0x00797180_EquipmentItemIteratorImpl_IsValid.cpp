// Candidate for 0x00797180 EquipmentItemIteratorImpl::IsValid.

class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl() {}
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual int IsValid() = 0;
    virtual void* Current() = 0;
    virtual int CurrentId() = 0;
    virtual void* CurrentLocation(void* outRecord) = 0;
};

class EquipmentItemIteratorImpl : public ItemIteratorImpl {
public:
    virtual ~EquipmentItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual int IsValid();
    virtual void* Current();
    virtual int CurrentId();
    virtual void* CurrentLocation(void* outRecord);
    ItemIteratorImpl* liveSlots;
    ItemIteratorImpl* set0;
    ItemIteratorImpl* set1;
};

// FUNCTION: 0x00797180
int EquipmentItemIteratorImpl::IsValid()
{
    ItemIteratorImpl* p = liveSlots;
    if (p != 0 && (unsigned char)p->IsValid())
        goto found;
    p = set0;
    if (p != 0 && (unsigned char)p->IsValid())
        goto found;
    p = set1;
    if (p == 0)
        goto notfound;
    if (!(unsigned char)p->IsValid())
        goto notfound;
    goto found;
notfound:
    return 0;
found:
    return 1;
}


