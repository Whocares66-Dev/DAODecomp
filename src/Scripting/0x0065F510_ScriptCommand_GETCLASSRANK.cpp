#include <windows.h>

class CCCreature {
public:
    int ForScript_GetClassRank(int rank);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopInteger(int* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETCLASSRANK(int, int);
};

// FUNCTION: 0x0065F510
int ScriptCommand::GETCLASSRANK(int, int)
{
    unsigned int obj;
    int rank;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -638;
    if (g_pVirtualMachine->StackPopInteger(&rank) == 0)
        return -638;
    int result = 0;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        result = c->ForScript_GetClassRank(rank);
    if (g_pVirtualMachine->StackPushInteger(result) != 0)
        return 0;
    return -639;
}
