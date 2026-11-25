#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCParty;

class CClientExoApp {
public:
    CCParty* GetParty();
};

#include "CCParty.h"




extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00660AA0
int ScriptCommand::GETHERO(int, int)
{
    DWORD id = 0xffffffff;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        id = party->GetHero();
    int r = g_pVirtualMachine->StackPushObject((int)id);
    return (r != 0) ? 0 : -638;
}
