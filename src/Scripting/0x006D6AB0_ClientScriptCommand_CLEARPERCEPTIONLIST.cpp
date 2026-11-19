#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(void* out);
};

class CCCreature {
public:
    void ForScript_ClearPerceptionList();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(void* id);
};

extern CVirtualMachine* g_VirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ClientScriptCommand {
public:
    int CLEARPERCEPTIONLIST(int commandId, int argumentCount);
};

// FUNCTION: 0x006D6AB0
int ClientScriptCommand::CLEARPERCEPTIONLIST(int commandId, int argumentCount)
{
    void* obj;
    int r = g_VirtualMachine->StackPopObject(&obj);
    if (r == 0)
        return -0x27f;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_ClearPerceptionList();
    return 0;
}
