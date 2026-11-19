class ItemIteratorHandle {
public:
    ~ItemIteratorHandle();
    void* handle;
};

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
    ItemIteratorHandle liveSlots;
    ItemIteratorHandle set0;
    ItemIteratorHandle set1;
};

// FUNCTION: 0x00797110
EquipmentItemIteratorImpl::~EquipmentItemIteratorImpl()
{
}
