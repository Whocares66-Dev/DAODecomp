#include "SmartData/Attribute.h"
// Candidate for 0x0073F6F0 Inventory::FindItemLocation. Check: python tools/daocheck.py <this file>

class ItemLocation {
public:
    virtual ~ItemLocation() {}
    virtual void Add(void* a);
    virtual void* Remove(void* outRecord, void* item, int count);
    virtual void* RemoveByTag(void* outRecord, void* tag, int count);
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void* save_struct, unsigned int field_id);
    virtual void LoadItemList(void* structReader, unsigned int listId);
    virtual void vf1C();
    virtual void SameKey() = 0;
    virtual unsigned int GetItemByIndex(unsigned int index) = 0;
    virtual void ReAddItem(void* item);
    virtual int GetSortMode();
    virtual bool CanAdd(void* item, void* location);
    virtual bool CanRemove(void* item);
    virtual void InsertItem(void* item, void* location) = 0;
    virtual void RemoveItem(void* item) = 0;
    virtual int GetItemCount() = 0;
    virtual bool ContainsItem(unsigned int itemId) = 0;
    virtual void* GetItemAt(void* location) = 0;
    virtual void* FindItemLocation(void* out, void* item) = 0;
    virtual void* FindLocationFor(void* outLocation, void* item) = 0;
    virtual void OnItemAdded();
    virtual void OnItemRemoved();
    virtual void* CreateIterator() = 0;
    virtual void* PositionToLocation(void* outLocation, void* positionIn);
    virtual void* LocationToPosition(void* outVector, void* locationIn);
    int ownerId;
    void* FindItemLocationOrInvalid(void* out, void* item);  // 0x007612E0, direct call
};



class Inventory : public ItemLocation {
public:
    SmartData::Attribute<ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> backpack;  // +0x8
    void* FindItemLocation(void* out, void* item);
};

// FUNCTION: 0x0073F6F0
void* Inventory::FindItemLocation(void* out, void* item) {
    backpack.Get()->FindItemLocationOrInvalid(out, item);
    return out;
}
