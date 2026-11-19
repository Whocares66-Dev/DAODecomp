#include <windows.h>

class CCCreature {
public:
    void ForScript_SwitchWeaponSet(unsigned int index);
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(unsigned int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SWITCHWEAPONSET(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065CCC0
int ScriptCommand::SWITCHWEAPONSET(int, int)
{
    unsigned int obj;
    unsigned int idx;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById(obj);
    if (c != 0)
        c->ForScript_SwitchWeaponSet(idx);
    return 0;
}
