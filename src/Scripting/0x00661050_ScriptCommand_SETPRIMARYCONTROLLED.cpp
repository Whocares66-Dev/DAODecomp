#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCCreature;

class CCParty {
public:
    unsigned char SetSelection(unsigned int id, int click, int arg);
};

class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

#include "CCCreature.h"




// FUNCTION: 0x00661050
int ScriptCommand::SETPRIMARYCONTROLLED(int, int)
{
    int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        CCCreature* c = g_clientExoApp->GetCreatureById(id);
        c->ForScript_SetControllable(true);
        if (c != 0 && c->controllable != 0) {
            int dead = c->IsDead();
            if (dead == 0)
                party->SetSelection(id, dead, 1);
        }
    }
    return 0;
}
