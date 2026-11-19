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

struct Stub {
    static bool ReturnFalse();
};

class ScriptCommand {
public:
    int SETIMMORTAL(int, int);
};

// FUNCTION: 0x00659C50
int ScriptCommand::SETIMMORTAL(int, int)
{
    int obj;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    int* p = (int*)g_clientExoApp->GetObjectById(obj);
    if (p == 0)
        return 0;
    Stub::ReturnFalse();
    typedef void (__thiscall *VFn)(void*, int);
    VFn fn = (VFn)((*(void***)p)[0x16c / 4]);
    fn(p, flag);
    return 0;
}
