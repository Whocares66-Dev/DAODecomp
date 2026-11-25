#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCParty;

class CCCreature {
public:
    void ForScript_SwitchWeaponSet(unsigned int index);
};

class CClientExoApp {
public:
    char pad0[0x114];
    int gameModeController;
    CCParty* GetParty();
    int GetControlledCreatureId();
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D5DB0
int ClientScriptCommand::SWITCHWEAPONSET(int commandId, int argumentCount)
{
    int value;
    if (g_VirtualMachine->StackPopInteger(&value) == 0)
        return -0x27f;
    if (g_clientExoApp->gameModeController != 0) {
        g_clientExoApp->GetParty();
        int id;
        if (g_clientExoApp == 0)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        CCCreature* c = g_clientExoApp->GetCreatureById(id);
        if (c != 0)
            c->ForScript_SwitchWeaponSet(value);
    }
    return 0;
}
