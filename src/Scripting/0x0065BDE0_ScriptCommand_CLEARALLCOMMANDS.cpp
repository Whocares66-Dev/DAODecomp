#include <windows.h>

class CCObject {
public:
    void ForScript_ClearAllCommands(bool a, int b);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CLEARALLCOMMANDS(int, int);
};

// FUNCTION: 0x0065BDE0
int ScriptCommand::CLEARALLCOMMANDS(int, int)
{
    int result = 0;
    unsigned int objectId = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -639;
    int flag = 1;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        obj->ForScript_ClearAllCommands(flag == 1, 0);
        result = 1;
    }
    return g_pVirtualMachine->StackPushInteger(result) != 0 ? 0 : -638;
}
