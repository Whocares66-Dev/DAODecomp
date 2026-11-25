#include "SmartData/Attribute.h"
// Candidate for 0x0073F670 Inventory::GetItemCount. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ItemLocation {
public:
    int pad0[2];  // 0x00..0x07 (vptr, ownerId)
    int GetItemCount();  // 0x00761220, direct (non-virtual) call
};



class Inventory : public ItemLocation {
public:
    SmartData::Attribute<ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> backpack;  // +0x8
    int GetItemCount();
};

// FUNCTION: 0x0073F670
int Inventory::GetItemCount() {
    return backpack.Get()->GetItemCount();
}
