#include "CVirtualMachine.h"
#include <windows.h>



class CCCreature {
public:
    void ForScript_EndHeartbeat();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ENDHEARTBEAT(int, int);
};

// FUNCTION: 0x00666400
int ScriptCommand::ENDHEARTBEAT(int, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_EndHeartbeat();
    return 0;
}
