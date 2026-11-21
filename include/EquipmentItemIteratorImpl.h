#pragma once
class ItemContainer;
struct SlotInfo { int slot; int set; SlotInfo() : slot(0), set(0) {} };
struct ItemLocation {
    __int64 id; SlotInfo info; volatile int e; volatile int f;
    ItemLocation(const SlotInfo& i) { id = 0; info = i; f = -1; e = -1; }
    ItemLocation(int s) { SlotInfo i; i.slot = s; i.set = -1; id = 0; info = i; f = -1; e = -1; }
};
class ItemIteratorImpl {
public:
    virtual ~ItemIteratorImpl() {}
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual int IsValid() = 0;
    virtual void* Current() = 0;
    virtual int CurrentId() = 0;
    virtual ItemLocation CurrentLocation() = 0;
};
class ItemIteratorHandle {
public:
    ItemIteratorHandle(ItemContainer* container);
    ~ItemIteratorHandle();
    ItemIteratorImpl* impl;
    operator ItemIteratorImpl*() const { return impl; }
    unsigned char IsValid() const { if (impl != 0) return (unsigned char)impl->IsValid(); return 0; }
    ItemLocation* CurrentLocation(ItemLocation* out) const;
};
class EquipmentSet { public: int pad[8]; };
class Equipment { public: int pad0[9]; int pad1[9]; EquipmentSet* begin; EquipmentSet* end; };
class EquipmentItemIteratorImpl : public ItemIteratorImpl {
public:
    EquipmentItemIteratorImpl(Equipment* eq);
    virtual ~EquipmentItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual int IsValid();
    virtual void* Current();
    virtual int CurrentId();
    virtual ItemLocation CurrentLocation();
    ItemIteratorHandle liveSlots, set0, set1;
};







