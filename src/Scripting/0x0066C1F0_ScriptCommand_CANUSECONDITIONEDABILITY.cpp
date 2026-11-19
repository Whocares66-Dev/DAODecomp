#include <windows.h>

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

class ScriptBackend {
public:
    int ForScript_CanUseConditionedAbility(int a, int b, int c);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CANUSECONDITIONEDABILITY(int, int);
};

// FUNCTION: 0x0066C1F0
int ScriptCommand::CANUSECONDITIONEDABILITY(int, int)
{
    int obj;
    int b;
    int a;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    int creature = g_clientExoApp->GetCreatureById(obj);
    int value = 0;
    if (creature != 0) {
        ScriptBackend* sb = (ScriptBackend*)((SmartData::Attribute*)(creature + 0x7c4))->Get();
        value = (sb->ForScript_CanUseConditionedAbility(a, b, 0) == 1);
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
