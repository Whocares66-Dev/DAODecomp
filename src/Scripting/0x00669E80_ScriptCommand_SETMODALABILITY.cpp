#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCCreatureStats;



class CCCreatureStats {
public:
    void ForScript_Engine_SetModalAbilityGUI(int, int, int);
};



class CreatureStub {
public:
    int pad[0x7c4 / 4];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

class CClientExoApp {
public:
    CreatureStub* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00669E80
int ScriptCommand::SETMODALABILITY(int, int)
{
    int a = 0x80000000;
    int b = 0x80000000;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return 0xfffffd81;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return 0xfffffd81;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return 0xfffffd81;
    CreatureStub* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0) {
        c->attr.Get()->ForScript_Engine_SetModalAbilityGUI(a, b, 0);
    }
    return 0;
}
