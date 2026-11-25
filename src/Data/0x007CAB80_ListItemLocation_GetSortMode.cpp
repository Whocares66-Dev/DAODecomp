#include "SmartData/Attribute.h"
// Candidate for 0x007CAB80 ListItemLocation::GetSortMode. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



class ListItemLocation {
public:
    int pad0[14];                    // +0x00..+0x37
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> sortMode;   // +0x38 (the Attribute<int>)
    int GetSortMode();
};

// FUNCTION: 0x007CAB80
int ListItemLocation::GetSortMode()
{
    return sortMode.Get();
}
