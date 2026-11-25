#include "SmartData/Attribute.h"
#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class Equipment {
public:
    int GetActiveWeaponSet();
};



class CCParty;

class CCreature {
public:
    char pad0[0xbe0];
    SmartData::Attribute<Equipment*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> equipAttr;
};



class CClientExoApp {
public:
    char pad0[0x114];
    void* gameModeController;
    CCParty* GetParty();
    int GetControlledCreatureId();
    CCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D5D40
int ClientScriptCommand::GETACTIVEWEAPONSET(int commandId, int argumentCount)
{
    int weaponSet = 0;
    if (g_clientExoApp->gameModeController != 0) {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        CCreature* c = g_clientExoApp->GetCreatureById(id);
        if (c != 0) {
            Equipment* e = c->equipAttr.Get();
            weaponSet = e->GetActiveWeaponSet();
        }
    }
    int r = g_VirtualMachine->StackPushInteger(weaponSet);
    return r != 0 ? 0 : -0x27e;
}
