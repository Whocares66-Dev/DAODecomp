#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CObject {
public:
    char pad0[0x2c6];
    bool forceVisible;
};

class CClientExoApp {
public:
    CObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETFORCEVISIBLE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00661C00
int ScriptCommand::SETFORCEVISIBLE(int, int)
{
    int flag = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->forceVisible = flag != 0;
    return 0;
}
