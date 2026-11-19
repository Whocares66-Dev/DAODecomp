#include <windows.h>

class ScriptBackend {
public:
    void ForScript_SetFollowerLocked(int obj, bool locked);
};

class CCPlayer {
public:
    char pad0[0x58];
    ScriptBackend* party;
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETFOLLOWERLOCKED(int, int);
};

// FUNCTION: 0x0065EB40
int ScriptCommand::SETFOLLOWERLOCKED(int, int)
{
    int obj;
    int n;
    obj = -1;
    n = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    CCPlayer* pl = g_clientExoApp->player;
    if (pl != 0) {
        ScriptBackend* party = pl->party;
        if (party != 0)
            party->ForScript_SetFollowerLocked(obj, n != 0);
    }
    return 0;
}
