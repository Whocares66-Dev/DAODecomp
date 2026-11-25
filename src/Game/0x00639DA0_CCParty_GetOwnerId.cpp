#include "SmartData/Attribute.h"
// Candidate for 0x00639DA0 CCParty::GetOwnerId. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



class CCParty {
public:
    unsigned int GetOwnerId();
};

// FUNCTION: 0x00639DA0
unsigned int CCParty::GetOwnerId()
{
    return ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this - 0x6C))->Get();
}
