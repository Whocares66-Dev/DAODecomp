#include <windows.h>

class CCCreatureStats;

namespace SmartData {
class Attribute {
public:
    CCCreatureStats* Get();
};
}

class CCCreature;

class CClientExoApp {
public:
    CCCreature* GetCreatureById(unsigned int id);
};

class CCCreatureStats {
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
    CCCreature* creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
    {
        CCCreatureStats* stats = ((SmartData::Attribute*)((char*)creature + 0x7c4))->Get();
        if (stats != 0)
            stats->ForScript_SetAutoLevelUp(value);
    }
    return 0;
}
