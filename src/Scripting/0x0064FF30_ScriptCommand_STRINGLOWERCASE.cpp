#include "CVirtualMachine.h"
#include "ECBase/ECString.h"
#include <windows.h>

class ScriptCommand {
public:
    int STRINGLOWERCASE(int, int);
};

// FUNCTION: 0x0064FF30
int ScriptCommand::STRINGLOWERCASE(int, int)
{
    ECBase::ECString a;
    ECBase::ECString b;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    ((ECBase::ECString*)&a)->ToLowerAscii(b);
    if (g_pVirtualMachine->StackPushString(&b) == 0)
        return -638;
    return 0;
}
