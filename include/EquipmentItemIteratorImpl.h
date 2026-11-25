#pragma once
class ItemContainer;
#include "ItemLocationKey.h"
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







