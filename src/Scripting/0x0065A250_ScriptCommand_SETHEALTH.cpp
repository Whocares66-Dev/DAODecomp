#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    void* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETHEALTH(int, int);
};

// FUNCTION: 0x0065A250
int ScriptCommand::SETHEALTH(int, int)
{
    int id;
    int health;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&health) == 0)
        return -639;
    void* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0) {
        int* vt = *(int**)obj;
        typedef void (__thiscall *SetFn)(void*, int, int);
        ((SetFn)vt[0x124 / 4])(obj, (short)health, 1);
    }
    return 0;
}
