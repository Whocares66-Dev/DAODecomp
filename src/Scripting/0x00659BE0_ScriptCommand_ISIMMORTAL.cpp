#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* out);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISIMMORTAL(int, int);
};

// FUNCTION: 0x00659BE0
int ScriptCommand::ISIMMORTAL(int, int)
{
    int obj;
    int result = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int* p = (int*)g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        typedef int (__thiscall *Fn)(void*);
        result = ((Fn)((int*)(*p))[0x5A])(p);
    }
    return (g_pVirtualMachine->StackPushInteger(result) != 0) ? 0 : -638;
}
