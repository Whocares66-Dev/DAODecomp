#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCParty {
public:
    unsigned char SetSelection(unsigned int id, unsigned char click, int arg);
};

#include "CCCreature.h"


class CClientExoApp {
public:
    CCParty* GetParty();
    CCCreature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D7DE0
int ClientScriptCommand::SETPRIMARYCONTROLLED(int commandId, int argumentCount)
{
    void* obj;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        CCCreature* creature = g_clientExoApp->GetCreatureById((unsigned int)obj);
        creature->ForScript_SetControllable(true);
        if (creature != 0 && creature->controllable) {
            int click = ((int (__thiscall*)(CCCreature*))((void**)*(void**)creature)[0x1d0 / 4])(creature);
            if (click == 0)
                party->SetSelection((unsigned int)obj, (unsigned char)click, 1);
        }
    }
    return 0;
}
