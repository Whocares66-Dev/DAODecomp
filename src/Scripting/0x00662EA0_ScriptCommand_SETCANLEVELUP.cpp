#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopObject(void** value);
};

class CCCreature {
public:
    void UpdateCanLevelUp();
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETCANLEVELUP(int, int);
};

// FUNCTION: 0x00662EA0
int ScriptCommand::SETCANLEVELUP(int, int count)
{
    void* obj = (void*)-1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (count >= 2 && g_pVirtualMachine->StackPopInteger(&count) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById((unsigned int)obj);
    if (c != 0)
        c->UpdateCanLevelUp();
    return 0;
}
