#include "SmartData/Attribute.h"
// Candidate for 0x0073F6D0 Inventory::GetItemAt. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ItemLocation {
public:
    int pad0[2];  // 0x00..0x07 (vptr, ownerId)
    void* GetItemAt(int index);  // 0x00761260, direct (non-virtual) call
};



class Inventory : public ItemLocation {
public:
    SmartData::Attribute<ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> backpack;  // +0x8
    void* GetItemAt(void* record);
};

// FUNCTION: 0x0073F6D0
void* Inventory::GetItemAt(void* record) {
    return backpack.Get()->GetItemAt((int)record);
}
