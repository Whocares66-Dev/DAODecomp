#include <windows.h>

class CCParty {
public:
    int GetActiveCount();
};

class CCPlayer {
public:
    int pad0[0x58 / 4];
    CCParty* party;
};

class CClientExoApp {
public:
    int pad0[0xd0 / 4];
    CCPlayer* player;
};

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPARTYSIZE(int, int);
};

// FUNCTION: 0x0065E610
int ScriptCommand::GETPARTYSIZE(int, int)
{
    int count = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
        count = p->party->GetActiveCount();
    int r = g_pVirtualMachine->StackPushInteger(count);
    return r != 0 ? 0 : -0x27e;
}
