#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptBackend {
public:
    void ForScript_SetFollowerSubState(int, int);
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

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETFOLLOWERSUBSTATE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065EA50
int ScriptCommand::SETFOLLOWERSUBSTATE(int, int)
{
    int obj = -1;
    int n = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&n) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0) {
        ScriptBackend* s = p->party;
        if (s != 0)
            s->ForScript_SetFollowerSubState(obj, n);
    }
    return 0;
}
