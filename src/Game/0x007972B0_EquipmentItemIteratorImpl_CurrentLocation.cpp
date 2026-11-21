class ItemIteratorImpl;

struct SlotInfo {
    int slot;
    int set;
    SlotInfo() : slot(0), set(0) {}
};

struct ItemLocation {
    __int64 id;
    SlotInfo info;
    volatile int e;
    volatile int f;
    ItemLocation(const SlotInfo& i) { id = 0; info = i; f = -1; e = -1; }
    ItemLocation(int s) { SlotInfo i; i.slot = s; i.set = -1; id = 0; info = i; f = -1; e = -1; }
};

class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl() {}
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual bool IsValid() = 0;
    virtual void* Current() = 0;
    virtual int CurrentId() = 0;
    virtual ItemLocation CurrentLocation() = 0;
};

class ItemIteratorHandle {
public:
    ItemIteratorImpl* impl;
    bool IsValid() const { return impl != 0 ? impl->IsValid() : false; }
    ItemLocation* CurrentLocation(ItemLocation* out) const;
};

class EquipmentItemIteratorImpl : public ItemIteratorImpl {
public:
    virtual ~EquipmentItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual bool IsValid();
    virtual void* Current();
    virtual int CurrentId();
    virtual ItemLocation CurrentLocation();
    ItemIteratorHandle liveSlots;
    ItemIteratorHandle set0;
    ItemIteratorHandle set1;
};

// FUNCTION: 0x007972B0
ItemLocation EquipmentItemIteratorImpl::CurrentLocation()
{
    int storage[6];
    ItemLocation* temp = (ItemLocation*)storage;
    int slot;
    if (liveSlots.IsValid()) {
        slot = liveSlots.CurrentLocation(temp)->info.slot;
    } else if (set0.IsValid()) {
        SlotInfo info;
        info.slot = set0.CurrentLocation(temp)->info.slot;
        info.set = 0;
        return ItemLocation(info);
    } else if (set1.IsValid()) {
        SlotInfo info;
        info.slot = set1.CurrentLocation(temp)->info.slot;
        info.set = 1;
        return ItemLocation(info);
    } else {
        slot = 0xff;
    }
    return ItemLocation(slot);
}

