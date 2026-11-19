#include <windows.h>

class CCParty {
public:
    unsigned int GetHero();
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPushObject(int value);
};

extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETHERO(int commandId, int argumentCount);
};

// FUNCTION: 0x006D7AD0
int ClientScriptCommand::GETHERO(int commandId, int argumentCount)
{
    int hero = -1;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        hero = party->GetHero();
    }
    int r = g_VirtualMachine->StackPushObject(hero);
    return r != 0 ? 0 : -0x27e;
}
