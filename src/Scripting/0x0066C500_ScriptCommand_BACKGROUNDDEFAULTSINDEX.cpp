#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    void* GetCreatureById(unsigned int id);
};

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class CCCreatureStats {
public:
    int ForScript_GetBackgroundDefaultsIndex();
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int BACKGROUNDDEFAULTSINDEX(int, int);
};

// FUNCTION: 0x0066C500
int ScriptCommand::BACKGROUNDDEFAULTSINDEX(int, int)
{
    int value = -1;
    int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    char* creature = (char*)g_clientExoApp->GetCreatureById(obj);
    if (creature != 0) {
        SmartData::Attribute* attr = (SmartData::Attribute*)(creature + 0x7c4);
        CCCreatureStats* stats = (CCCreatureStats*)attr->Get();
        if (stats != 0)
            value = stats->ForScript_GetBackgroundDefaultsIndex();
    }
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}
