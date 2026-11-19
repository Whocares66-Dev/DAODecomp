#include <windows.h>

class CCCreature {
public:
    void ForScript_EnableWeaponTrail(bool enable);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ENABLEWEAPONTRAIL(int, int);
};

// FUNCTION: 0x0065E420
int ScriptCommand::ENABLEWEAPONTRAIL(int, int)
{
    unsigned int obj = 0xffffffff;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_EnableWeaponTrail(flag != 0);
    return 0;
}
