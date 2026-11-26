#include "SmartData/Attribute.h"
#include "CCParty.h"
class CCParty;



class CCCreature {
public:
    int pad0;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;  // 0x4
    CCParty* GetParty();
    bool IsActivePartyMember();
};



// FUNCTION: 0x006A2CE0
bool CCCreature::IsActivePartyMember()
{
    if (GetParty() != 0)
    {
        unsigned int id = attr.Get();
        int r = GetParty()->IsInParty(id);
        if (r == 1) return true;
        return false;
    }
    return false;
}
