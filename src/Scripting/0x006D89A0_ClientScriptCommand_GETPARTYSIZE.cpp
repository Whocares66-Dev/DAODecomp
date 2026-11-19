#include <windows.h>

class CCParty {
public:
    int pad0[0x238 / 4];
    unsigned* firstId;
    unsigned* lastId;
};

class CClientExoApp {
public:
    CCParty* GetParty();
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_VirtualMachine;

class ClientScriptCommand {
public:
    int GETPARTYSIZE(int commandId, int argumentCount);
};

// FUNCTION: 0x006D89A0
int ClientScriptCommand::GETPARTYSIZE(int commandId, int argumentCount)
{
    int count = 0;
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        int n;
        if (party->firstId == 0)
            n = 0;
        else
            n = ((int)party->lastId - (int)party->firstId) >> 2;
        count = n;
    }
    int r = g_VirtualMachine->StackPushInteger(count);
    return r != 0 ? 0 : -0x27e;
}
