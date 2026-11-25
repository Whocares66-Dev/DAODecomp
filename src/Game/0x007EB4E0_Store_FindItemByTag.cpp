#include "SmartData/Attribute.h"
// Candidate for 0x007EB4E0 Store::FindItemByTag. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



class ItemLocation {
public:
    void* FindByTag(void* tag);
};

class Store {
public:
    int unk0;
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    void* FindItemByTag(void* tag);
};

// FUNCTION: 0x007EB4E0
void* Store::FindItemByTag(void* tag)
{
    return ((ItemLocation*)attr.Get())->FindByTag(tag);
}
