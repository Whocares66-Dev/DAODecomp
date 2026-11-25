#include "SmartData/Attribute.h"
// Candidate for 0x007F4F40 SlotItemLocation::GetItemIdAt. Check: python tools/daocheck.py <this file>



struct ItemRecord {
    int pad0;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

class SlotItemLocation {
public:
    ItemRecord* ItemIn(int slot);
    unsigned int GetItemIdAt(int slot);
};

// FUNCTION: 0x007F4F40
unsigned int SlotItemLocation::GetItemIdAt(int slot)
{
    ItemRecord* item = ItemIn(slot);
    if (item != 0) {
        return item->attr.Get();
    }
    return 0xffffffff;
}
