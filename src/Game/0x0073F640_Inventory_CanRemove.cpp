#include "SmartData/Attribute.h"
// Candidate for 0x0073F640 Inventory::CanRemove.

class ItemLocation {
public:
    int pad0[2];  // 0x00..0x07 (vptr, ownerId)
    bool CanRemoveChecked(void* item);  // 0x007611E0, direct (non-virtual) call
};



class Inventory : public ItemLocation {
public:
    SmartData::Attribute<ItemLocation*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> backpack;  // +0x8
    unsigned char CanRemove(void* item);
};

// FUNCTION: 0x0073F640
unsigned char Inventory::CanRemove(void* item)
{
    if (((char*)item)[0x2c4] != 0)
        return 1;
    if (*(short*)((char*)item + 0x464) == 0x11)
        return 1;
    return backpack.Get()->CanRemoveChecked(item);
}
