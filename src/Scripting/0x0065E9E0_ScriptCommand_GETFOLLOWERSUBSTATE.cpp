#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptBackend {
public:
    int ForScript_GetFollowerSubState(int obj);
};

class CCParty;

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
    int GETFOLLOWERSUBSTATE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065E9E0
int ScriptCommand::GETFOLLOWERSUBSTATE(int, int)
{
    int obj = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
        result = p->party->ForScript_GetFollowerSubState(obj);
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -638;
}
