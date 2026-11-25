#include "SmartData/Attribute.h"
// Candidate for 0x007EB500 Store::GetItemLocation. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



class Store {
public:
    void* GetItemLocation();
    int unk0;
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

// FUNCTION: 0x007EB500
void* Store::GetItemLocation()
{
    return attr.Get();
}
