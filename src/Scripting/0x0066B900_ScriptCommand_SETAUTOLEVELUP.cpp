#include <windows.h>

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CClientExoApp {
public:
    int GetCreatureById(unsigned int id);
};

class ScriptBackend {
public:
    void ForScript_SetAutoLevelUp(int value);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETAUTOLEVELUP(int, int);
};

// FUNCTION: 0x0066B900
int ScriptCommand::SETAUTOLEVELUP(int, int)
{
    int obj = -1;
    int value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    value = 0;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    int creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
    {
        ScriptBackend* backend = (ScriptBackend*)((SmartData::Attribute*)(creature + 0x7c4))->Get();
        if (backend != 0)
            backend->ForScript_SetAutoLevelUp(value);
    }
    return 0;
}
