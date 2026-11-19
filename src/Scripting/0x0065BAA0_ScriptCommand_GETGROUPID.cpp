#include <windows.h>

class CExoObject {
public:
    char pad0[0x3c0];
    int field3C0;
};

class CClientExoApp {
public:
    CExoObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETGROUPID(int, int);
};

// FUNCTION: 0x0065BAA0
int ScriptCommand::GETGROUPID(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = -1;
    CExoObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        value = obj->field3C0;
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
