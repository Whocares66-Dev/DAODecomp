#include "SmartData/Attribute.h"
class CCCreatureStats;



class CCObject {
public:
    int GetCurrentCommandType();
    void ForScript_ClearAllCommands(int a1, int a2);
};

class CCCreatureStats {
public:
    void UpdateQuickbarUsable();
};

class CCCreature : public CCObject {
public:
    int pad0[0x7C4 / 4];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stats;
    void ForScript_SwitchWeaponSet(int which);
    bool HandleMessage_SwitchWeaponSetMessage(void* message);
};

// FUNCTION: 0x006AB380
bool CCCreature::HandleMessage_SwitchWeaponSetMessage(void* message)
{
    int type = GetCurrentCommandType();
    if (type == 1 || type == 0x19)
    {
        ForScript_ClearAllCommands(1, 0);
    }
    ForScript_SwitchWeaponSet(-1);
    CCCreatureStats* s = stats.Get();
    s->UpdateQuickbarUsable();
    return true;
}
