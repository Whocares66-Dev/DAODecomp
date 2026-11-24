#include "ECBase/ECString.h"
#include <windows.h>

class CVirtualMachine {
public:
    int StackPopString(ECBase::ECString* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int STRINGTOINT(int, int);
};

// FUNCTION: 0x0064F510
int ScriptCommand::STRINGTOINT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    int v = ((ECBase::ECString*)&s)->WideToLongSigned();
    if (g_pVirtualMachine->StackPushInteger(v) == 0)
        return -638;
    return 0;
}
