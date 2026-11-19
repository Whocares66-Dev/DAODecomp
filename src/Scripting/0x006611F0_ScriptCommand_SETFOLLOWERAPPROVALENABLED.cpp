#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCParty {
public:
    void SetApprovalEnabled(int obj, bool enabled);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETFOLLOWERAPPROVALENABLED(int, int);
};

// FUNCTION: 0x006611F0
int ScriptCommand::SETFOLLOWERAPPROVALENABLED(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        party->SetApprovalEnabled(obj, flag != 0);
    return 0;
}
