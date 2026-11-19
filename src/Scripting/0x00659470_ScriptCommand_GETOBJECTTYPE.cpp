#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETOBJECTTYPE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00659470
int ScriptCommand::GETOBJECTTYPE(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int t = 0;
    unsigned int obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        unsigned char ty = *(unsigned char*)(obj + 0x14);
        t = 1 << (ty - 1);
    }
    if (g_pVirtualMachine->StackPushInteger(t) != 0)
        return 0;
    return -638;
}
