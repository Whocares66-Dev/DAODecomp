#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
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
    int GETAILEVEL(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00659DE0
int ScriptCommand::GETAILEVEL(int, int)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int value = -1;
    int obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0)
        value = *(int*)(obj + 0x2b0);
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
