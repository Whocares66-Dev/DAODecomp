#pragma once
#include <windows.h>

class ItemMove {
public:
    char pad[0x60];
    ItemMove();
    ~ItemMove();
    ItemMove& operator=(const ItemMove& other);
};

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void unk4();
    virtual void unk8();
    virtual ItemMove TakeByTag(void* tag, int count);
    int CountByTag(void* tag);
    static ItemMove MoveItemFindingPlace(void* item, ItemLocation* dest);
    static ItemMove MoveItemList(void* items, ItemLocation* loc);
    static ItemMove MoveAllItems(ItemLocation* src, ItemLocation* dst);
};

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
