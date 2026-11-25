#pragma once
class ItemContainer;
struct SlotInfo { int slot; int set; SlotInfo() : slot(0), set(0) {} };
struct ItemLocation {
    __int64 id; SlotInfo info; volatile int e; volatile int f;
    ItemLocation(const SlotInfo& i) { id = 0; info = i; f = -1; e = -1; }
    ItemLocation(int s) { SlotInfo i; i.slot = s; i.set = -1; id = 0; info = i; f = -1; e = -1; }
};
#include "ItemIteratorImpl.h"
#include "ItemIteratorHandle.h"
class EquipmentSet { public: int pad[8]; };
class Equipment { public: int pad0[9]; int pad1[9]; EquipmentSet* begin; EquipmentSet* end; };
class EquipmentItemIteratorImpl : public ItemIteratorImpl {
public:
    EquipmentItemIteratorImpl(Equipment* eq);
    virtual ~EquipmentItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual int IsValid();
    virtual CCItem* Current();
    virtual int CurrentId();
    virtual ItemLocationKey CurrentLocation();
    ItemIteratorHandle liveSlots, set0, set1;
};







