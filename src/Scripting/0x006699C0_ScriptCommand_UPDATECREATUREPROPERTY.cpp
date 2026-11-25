#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCCreatureStats {
public:
    void AddModifier(unsigned int id, float value, int a3);
    void AddToCurrent(int property, float value, int flag);
};

class CCreature {
public:
    char pad0[0x7c4];
    SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> stats;
};



class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006699C0
int ScriptCommand::UPDATECREATUREPROPERTY(int, int)
{
    int obj;
    int prop;
    float val;
    int mode;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&prop) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&val) == 0)
        return -639;
    mode = 1;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -639;
    CCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c == 0)
        return 0;
    if (c->stats.Get() == 0)
        return 0;
    switch (mode) {
    case 4:
        ((CCCreatureStats*)c->stats.Get())->AddModifier(prop, val, 1);
        break;
    case 3:
        ((CCCreatureStats*)c->stats.Get())->AddToCurrent(prop, val, 1);
        break;
    }
    return 0;
}
