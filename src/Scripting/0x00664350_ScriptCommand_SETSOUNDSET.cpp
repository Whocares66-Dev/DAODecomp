#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCCreature {
public:
    void ForScript_SetSoundSet(ECBase::ECString& s, int flag);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETSOUNDSET(int, int);
};

// FUNCTION: 0x00664350
int ScriptCommand::SETSOUNDSET(int, int)
{
    int obj = -1;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SetSoundSet(s, 1);
    return 0;
}
