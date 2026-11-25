#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCCreatureStats;





class CCCreature;

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class CCCreatureStats {
public:
    int ForScript_CanUseConditionedAbility(int a, int b, int c);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0066C1F0
int ScriptCommand::CANUSECONDITIONEDABILITY(int, int)
{
    int obj;
    int b;
    int a;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCCreature* creature = g_clientExoApp->GetCreatureById(obj);
    int value = 0;
    if (creature != 0) {
        CCCreatureStats* stats = ((SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)creature + 0x7c4))->Get();
        value = (stats->ForScript_CanUseConditionedAbility(a, b, 0) == 1);
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
