#include <windows.h>

class ScriptBackend {
public:
    int ForScript_GetFollowerState(int obj);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCPlayer {
public:
    int pad0[0x16];
    ScriptBackend* party;
};

class CClientExoApp {
public:
    int pad0[0x34];
    CCPlayer* player;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETFOLLOWERSTATE(int, int);
};

// FUNCTION: 0x0065E670
int ScriptCommand::GETFOLLOWERSTATE(int, int)
{
    int obj = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* pl = g_clientExoApp->player;
    if (pl != 0 && pl->party != 0)
        result = pl->party->ForScript_GetFollowerState(obj);
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -638;
}
