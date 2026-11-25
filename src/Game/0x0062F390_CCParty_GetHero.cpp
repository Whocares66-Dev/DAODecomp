#include "SmartData/Attribute.h"
// Candidate for 0x0062F390 CCParty::GetHero. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.



class CCParty {
public:
    unsigned int GetHero();
};

// FUNCTION: 0x0062F390
unsigned int CCParty::GetHero()
{
    return ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)this + 0x1F8))->Get();
}
