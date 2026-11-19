#include <windows.h>

class CCParty {
public:
    char pad0[1];
};

class ScriptBackend {
public:
    int ForScript_GetFollowerApproval(int);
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
    int GETFOLLOWERAPPROVAL(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00661190
int ScriptCommand::GETFOLLOWERAPPROVAL(int, int)
{
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    int result = 0;
    if (party != 0)
        result = ((ScriptBackend*)party)->ForScript_GetFollowerApproval(obj);
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}
