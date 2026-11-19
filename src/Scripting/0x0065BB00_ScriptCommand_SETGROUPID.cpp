#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETGROUPID(int, int);
};

// FUNCTION: 0x0065BB00
int ScriptCommand::SETGROUPID(int, int)
{
    unsigned int obj;
    int id;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    void* p = (void*)g_clientExoApp->GetObjectById(obj);
    if (p != 0) {
        void** vt = *(void***)p;
        ((void (__thiscall*)(void*, int))vt[0x170 / 4])(p, id);
    }
    return 0;
}
