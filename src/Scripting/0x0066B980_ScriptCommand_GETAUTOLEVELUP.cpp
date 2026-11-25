#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCCreatureStats {
public:
    unsigned int GetAutoLevelUp();
};



class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0066B980
int ScriptCommand::GETAUTOLEVELUP(int, int)
{
    int id = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = 0;
    int creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        CCCreatureStats* stats = (CCCreatureStats*)((SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(creature + 0x7c4))->Get();
        if (stats != 0)
            value = stats->GetAutoLevelUp();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -639;
}
