#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

class CCCreature {
public:
    void ForScript_SetClassRank(int a, int b);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCLASSRANK(int, int);
};

// FUNCTION: 0x0065F490
int ScriptCommand::SETCLASSRANK(int, int)
{
    int obj;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -638;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -638;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -638;
    CCCreature* c = (CCCreature*)g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SetClassRank(b, a);
    return 0;
}
