#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushInteger(int value);
};

class CCParty {
public:
    int IsInParty(unsigned int id);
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

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISFOLLOWER(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00660CF0
int ScriptCommand::ISFOLLOWER(int, int)
{
    unsigned int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCPlayer* p = g_clientExoApp->player;
    if (p != 0 && p->party != 0)
        result = p->party->IsInParty(obj);
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}
