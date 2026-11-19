#include <windows.h>

class CCObject {
public:
    int ForScript_IsDead();
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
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
    int ISDEAD(int, int);
};

// FUNCTION: 0x0065A3A0
int ScriptCommand::ISDEAD(int, int)
{
    unsigned int id;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int result = 0;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        result = obj->ForScript_IsDead();
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}
