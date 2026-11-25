#include "SmartData/Attribute.h"
// Candidate for 0x0073F600 Inventory::CanAdd.

class ItemLocation {
public:
    int pad0[2];  // 0x00..0x07 (vptr, ownerId)
    bool CanAddChecked(void* item, void* location);  // 0x007611A0, direct (non-virtual) call
};



class Inventory : public ItemLocation {
public:
    SmartData::Attribute<ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> backpack;  // +0x8
    unsigned char CanAdd(void* item, void* slot);
};

// FUNCTION: 0x0073F600
unsigned char Inventory::CanAdd(void* item, void* slot)
{
    if (((char*)item)[0x2c4] != 0)
        return 1;
    if (*(short*)((char*)item + 0x464) == 0x11)
        return 1;
    return backpack.Get()->CanAddChecked(item, slot);
}
