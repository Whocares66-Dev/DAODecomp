#include "SmartData/Attribute.h"
// Candidate for 0x0073F5E0 Inventory::GetItemByIndex.

class ItemLocation {
public:
    virtual ~ItemLocation();
    virtual void Add();
    virtual void* Remove(void* outRecord, void* item, int count);
    virtual void* RemoveByTag(void* outRecord, void* tag, int count);
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void* save_struct, unsigned int field_id);
    virtual void LoadItemList(void* structReader, unsigned int listId);
    virtual void vf1C();
    virtual void SameKey();
    virtual void* GetItemByIndex(unsigned int index);
    int ownerId;  // +0x4
};



class Inventory : public ItemLocation {
public:
    SmartData::Attribute<ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> backpack;  // +0x8
    void* GetItemByIndex(unsigned int index);
};

// FUNCTION: 0x0073F5E0
void* Inventory::GetItemByIndex(unsigned int index)
{
    return backpack.Get()->GetItemByIndex(index);
}
