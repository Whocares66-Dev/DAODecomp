#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETPLOT(int, int);
};

// FUNCTION: 0x00659B70
int ScriptCommand::SETPLOT(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    int* p = (int*)g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        typedef void (__thiscall *Fn)(void*, bool);
        Fn fn = (Fn)((*(void***)p)[0x164 / 4]);
        fn(p, flag != 0);
    }
    return 0;
}
