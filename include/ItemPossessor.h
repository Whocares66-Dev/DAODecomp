#pragma once
#include <windows.h>
// ItemMove is only named here (a return type): a file that calls these members includes ItemMove.h
class ItemMove;
#include "ItemLocation.h"

class ItemPossessor {
public:
    virtual ~ItemPossessor();
    virtual void* FindItemByTag(void* tag) = 0;
    virtual ItemMove TakeItemsByTag(void* tag, int count);
    virtual int CountItemsByTag(void* tag);
    virtual void SendInventoryFullTelemetry(bool* added);
    virtual int unk14() = 0;
    virtual ItemLocation* GetItemLocation() = 0;
    virtual void OnItemAdded(void* item);
    virtual void OnItemRemoved(void* item);
    ItemPossessor();
    void RaiseInventoryAddedEvent(void* item);
    void RaiseInventoryRemovedEvent(void* item);
    ItemMove MoveItemIn(void* item);
    ItemMove MoveItemListIn(void* items);
    ItemMove MoveAllItemsIn(unsigned int sourceId);

};
