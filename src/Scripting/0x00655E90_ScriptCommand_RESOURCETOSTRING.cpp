#include <windows.h>
#include "ECBase/ECString.h"



class CVirtualMachine {
public:
    int StackPopResource(ECBase::ECString* value);
    int StackPushString(ECBase::ECString* s);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int RESOURCETOSTRING(int, int);
};

// FUNCTION: 0x00655E90
int ScriptCommand::RESOURCETOSTRING(int, int)
{
    ECBase::ECString res;
    ECBase::ECString str;
    if (g_pVirtualMachine->StackPopResource(&res) == 0)
        return -639;
    str = res;
    if (g_pVirtualMachine->StackPushString(&str) == 0)
        return -638;
    return 0;
}
