#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCCreatureStats;



class CCCreatureStats {
public:
    int ForScript_GetQuickslot(int key);
};

class CCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute<CCCreatureStats*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> quickslots;
};

class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0066B800
int ScriptCommand::GETQUICKSLOT(int, int)
{
    int obj = -1;
    int key = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&key) == 0)
        return -639;
    CCreature* c = g_clientExoApp->GetCreatureById(obj);
    int value = 0;
    if (c != 0) {
        CCCreatureStats* sb = c->quickslots.Get();
        value = sb->ForScript_GetQuickslot(key);
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
