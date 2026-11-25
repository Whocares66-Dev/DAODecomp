#include "SmartData/Attribute.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class Equipment {
public:
    int GetActiveWeaponSet();
};



class CCreature {
public:
    char pad0[0xbe0];
    SmartData::Attribute<Equipment*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> equipAttr;
};



class CClientExoApp {
public:
    CCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0065CD20
int ScriptCommand::GETACTIVEWEAPONSET(int, int)
{
    int value = 0;
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCreature* c = g_clientExoApp->GetCreatureById(id);
    if (c != 0) {
        if (c->equipAttr.Get() != 0) {
            Equipment* e = c->equipAttr.Get();
            value = e->GetActiveWeaponSet();
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(value);
    return r != 0 ? 0 : -0x27e;
}
