#include "SmartData/Attribute.h"
// Candidate for 0x006A2B80 CCCreature::IsHostileTo.



class GroupHostility {
public:
    int ForScript_IsObjectHostile(unsigned int a, unsigned int b);
};

class CClientExoApp {
public:
    int pad0[0x1B0 / 4];
    GroupHostility* groupHostility;
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    int pad0[4 / 4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attribute;
    int IsHostileTo(int otherId);
};

// FUNCTION: 0x006A2B80
int CCCreature::IsHostileTo(int otherId)
{
    GroupHostility* hostility = g_clientExoApp->groupHostility;
    int result = 0;
    if (hostility != 0)
    {
        void* attr = attribute.Get();
        result = hostility->ForScript_IsObjectHostile((unsigned int)attr, (unsigned int)otherId);
    }
    return result;
}
