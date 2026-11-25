#include "CVirtualMachine.h"
#include <windows.h>

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class CCObject {
public:
    int GetCurrentCommand();
};

class ScriptCommand {
public:
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065BEF0
int ScriptCommand::GETCURRENTCOMMAND(int, int)
{
    int obj;
    int esi = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCObject* o = (CCObject*)g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        esi = o->GetCurrentCommand();
    return g_pVirtualMachine->StackPushEngineStructure(2, (void *)esi) != 0 ? 0 : -638;
}
