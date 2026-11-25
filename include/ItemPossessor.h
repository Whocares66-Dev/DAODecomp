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
    virtual unsigned int GetOwnerId() = 0;  // slot 5, 0x00639DA0 in CCParty's table (folded Attribute<uint>::Get thunk)
    virtual ItemLocation* GetItemLocation() = 0;
    virtual void OnItemAdded(void* item);
    virtual void OnItemRemoved(void* item);
    ItemPossessor();
    void RaiseInventoryAddedEvent(void* item);
    void RaiseInventoryRemovedEvent(void* item);
    ItemMove MoveItemIn(void* item);
    ItemMove MoveItemListIn(void* items);
    ItemMove MoveAllItemsIn(unsigned int sourceId);
    // 0x00763040: the library's form, the record through an out pointer (callers that build the record in a raw buffer
    // and destroy it by hand); returns out. The same function as the by-value form below.
    void* RemoveItemFromItsLocation(void* out, void* item, int count);
    // 0x00763040 ItemPossessor::RemoveItemFromItsLocation: thiscall (ecx is the possessor, object+0x440 for the callers;
    // the body ignores it), the record through the hidden result slot.
    ItemMove RemoveItemFromItsLocation(void* item, int count) throw();

};
