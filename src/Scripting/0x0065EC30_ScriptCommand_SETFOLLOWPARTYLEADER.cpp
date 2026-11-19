#include <windows.h>

class ScriptBackend {
public:
    void ForScript_SetFollowPartyLeader(int object, bool follow);
};

class CCParty {
public:
    char pad0[0];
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
    int SETFOLLOWPARTYLEADER(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065EC30
int ScriptCommand::SETFOLLOWPARTYLEADER(int, int)
{
    int obj = -1;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0) {
        ScriptBackend* b = p->party;
        if (b != 0)
            b->ForScript_SetFollowPartyLeader(obj, flag != 0);
    }
    return 0;
}
