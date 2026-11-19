#include <windows.h>

class CCParty {
public:
    void SetLeader(unsigned int leader);
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETPARTYLEADER(int, int);
};

// FUNCTION: 0x00661320
int ScriptCommand::SETPARTYLEADER(int, int)
{
    unsigned int uStack_4 = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&uStack_4) == 0)
        return -639;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        party->SetLeader(uStack_4);
    return 0;
}
