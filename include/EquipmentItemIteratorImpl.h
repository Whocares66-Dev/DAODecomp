#pragma once
class ItemContainer;
#include "ItemLocationKey.h"
#include "ItemIteratorImpl.h"
#include "ItemIteratorHandle.h"
#include "Equipment.h"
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







