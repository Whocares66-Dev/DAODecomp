#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CClientExoApp {
public:
    char pad0[0x2c4];
    unsigned char flag2c4;
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int ISPLOT(int, int);
};

// FUNCTION: 0x00659B10
int ScriptCommand::ISPLOT(int, int)
{
    unsigned int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    unsigned char b = 0;
    int o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        b = ((CClientExoApp*)o)->flag2c4;
    return g_pVirtualMachine->StackPushInteger((int)b) ? 0 : -638;
}
