#include <windows.h>

class CCCreatureStats {
public:
    unsigned int GetAutoLevelUp();
};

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

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* obj);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETAUTOLEVELUP(int, int);
};

// FUNCTION: 0x0066B980
int ScriptCommand::GETAUTOLEVELUP(int, int)
{
    unsigned int id = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    int value = 0;
    int creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0) {
        CCCreatureStats* stats = (CCCreatureStats*)((SmartData::Attribute*)(creature + 0x7c4))->Get();
        if (stats != 0)
            value = stats->GetAutoLevelUp();
    }
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -639;
}
