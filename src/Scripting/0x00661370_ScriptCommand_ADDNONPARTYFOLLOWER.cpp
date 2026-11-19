#include <windows.h>

class CCParty;

class ScriptBackend {
public:
    int ForScript_AddNonPartyFollower(int obj);
};

class CClientExoApp {
public:
    CCParty* GetParty();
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
    int ADDNONPARTYFOLLOWER(int, int);
};

// FUNCTION: 0x00661370
int ScriptCommand::ADDNONPARTYFOLLOWER(int, int)
{
    int obj = -1;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        result = ((ScriptBackend*)party)->ForScript_AddNonPartyFollower(obj);
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : -638;
}
