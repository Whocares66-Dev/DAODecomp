#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0065A330
int ScriptCommand::SETMAXHEALTH(int, int)
{
    struct { int obj; short value; } s;
    if (g_pVirtualMachine->StackPopObject(&s.obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger((int *)&s.value) == 0)
        return -639;
    void* target = (void*)g_clientExoApp->GetObjectById(s.obj);
    if (target != 0) {
        void** vtbl = *(void***)target;
        typedef void (__thiscall *Fn)(void*, int);
        ((Fn)vtbl[75])(target, (int)s.value);
    }
    return 0;
}
