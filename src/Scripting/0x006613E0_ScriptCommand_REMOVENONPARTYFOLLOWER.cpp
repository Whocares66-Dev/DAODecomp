#include <windows.h>

class CCParty {
public:
    void ForScript_RemoveNonPartyFollower(int obj);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REMOVENONPARTYFOLLOWER(int, int);
};

// FUNCTION: 0x006613E0
int ScriptCommand::REMOVENONPARTYFOLLOWER(int, int)
{
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        party->ForScript_RemoveNonPartyFollower(obj);
    return 0;
}
