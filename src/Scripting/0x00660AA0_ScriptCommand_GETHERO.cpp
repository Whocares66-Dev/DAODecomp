#include <windows.h>

class CCParty;

class CClientExoApp {
public:
    CCParty* GetParty();
};

class CCParty {
public:
    unsigned int GetHero();
};

class CVirtualMachine {
public:
    int StackPushObject(int value);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int GETHERO(int, int);
};

// FUNCTION: 0x00660AA0
int ScriptCommand::GETHERO(int, int)
{
    DWORD id = 0xffffffff;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0)
        id = party->GetHero();
    int r = g_pVirtualMachine->StackPushObject((int)id);
    return (r != 0) ? 0 : -638;
}
