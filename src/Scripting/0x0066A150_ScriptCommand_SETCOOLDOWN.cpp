#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCCreatureStats;



class CCCreatureStats {
public:
    void SetCooldown(int ability, float duration, void* tag);
};



class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0066A150
int ScriptCommand::SETCOOLDOWN(int, int argc)
{
    int obj;
    int ability;
    float duration;
    obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    ability = 0;
    if (g_pVirtualMachine->StackPopInteger(&ability) == 0)
        return -639;
    duration = 0.0f;
    if (g_pVirtualMachine->StackPopFloat(&duration) == 0)
        return -639;
    ECBase::ECString tag;
    if (argc >= 4) {
        if (g_pVirtualMachine->StackPopString(&tag) == 0)
            return -639;
    }
    int creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        CCCreatureStats* stats = ((SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 0x7c4))->Get();
        stats->SetCooldown(ability, duration, &tag);
    }
    return 0;
}
