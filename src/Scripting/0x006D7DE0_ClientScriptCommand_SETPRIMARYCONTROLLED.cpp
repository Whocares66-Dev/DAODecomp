#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCParty {
public:
    unsigned char SetSelection(unsigned int id, unsigned char click, int arg);
};

class CCCreature {
public:
    virtual void vslot00();
    void ForScript_SetControllable(bool value);
private:
    char pad04[0x7f9 - 4];
public:
    bool controllable7f9;
};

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
        if (creature != 0 && creature->controllable7f9) {
            int click = ((int (__thiscall*)(CCCreature*))((void**)*(void**)creature)[0x1d0 / 4])(creature);
            if (click == 0)
                party->SetSelection((unsigned int)obj, (unsigned char)click, 1);
        }
    }
    return 0;
}
