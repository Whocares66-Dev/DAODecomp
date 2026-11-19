#include <windows.h>

class CCCreature {
public:
    void SetCombatState(int state);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPopInteger(int* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCOMBATSTATE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065DD60
int ScriptCommand::SETCOMBATSTATE(int, int)
{
    int state = 0;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&state) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->SetCombatState(state);
    return 0;
}
