#include "CVirtualMachine.h"
#include <windows.h>



class CCParty {
public:
    void SetFollowerState(unsigned int id, int state);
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
    int REMOVEFROMPARTY(int, int);
};

// FUNCTION: 0x0065E5C0
int ScriptCommand::REMOVEFROMPARTY(int, int)
{
    int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0) {
        CCParty* party = p->party;
        if (party != 0)
            party->SetFollowerState(obj, 0);
    }
    return 0;
}
