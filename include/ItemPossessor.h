#pragma once

#include "ItemLocation.h"

class ItemPossessor
{
  public:
    virtual ~ItemPossessor();
    virtual CCItem *FindItemByTag(ECBase::ECString *tag) = 0;
    virtual ItemMove TakeItemsByTag(ECBase::ECString *tag, int count);
    virtual int CountItemsByTag(ECBase::ECString *tag);
    virtual void SendInventoryFullTelemetry(const ItemMove *move);
    virtual unsigned int GetOwnerId() = 0; // the possessor's object id
    virtual ItemLocation *GetItemLocation() = 0;
    virtual void OnItemAdded(CCItem *item);
    virtual void OnItemRemoved(CCItem *item);
    ItemPossessor();
    void RaiseInventoryAddedEvent(CCItem *item);
    void RaiseInventoryRemovedEvent(CCItem *item);
    ItemMove MoveItemIn(CCItem *item);
    ItemMove MoveItemListIn(ECBase::ECDynArray<CCItem *> *items);
    ItemMove MoveAllItemsIn(unsigned int sourceId);
    // 0x00763040 ItemPossessor::RemoveItemFromItsLocation: thiscall (ecx is the
    // possessor, object+0x440 for the callers; the body ignores it), the record
    // through the hidden result slot.
    ItemMove RemoveItemFromItsLocation(CCItem *item, int count);
};
