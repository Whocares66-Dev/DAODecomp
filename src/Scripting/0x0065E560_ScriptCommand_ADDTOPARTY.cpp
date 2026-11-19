#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCParty {
public:
    void SetFollowerState(unsigned id, int state);
};

class CCPlayer {
public:
    char pad0[0x58];
    CCParty* party;
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCPlayer* player;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ADDTOPARTY(int, int);
};

// FUNCTION: 0x0065E560
int ScriptCommand::ADDTOPARTY(int, int)
{
    unsigned id;
    unsigned other;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&other) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0) {
        CCParty* party = p->party;
        if (party != 0)
            party->SetFollowerState(id, 1);
    }
    return 0;
}
