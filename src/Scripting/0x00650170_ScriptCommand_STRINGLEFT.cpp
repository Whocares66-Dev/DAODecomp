#include "CVirtualMachine.h"
#include <windows.h>
#include "ECBase/ECString.h"

class ScriptCommand {
public:
    int STRINGLEFT(int, int);
};

// FUNCTION: 0x00650170
int ScriptCommand::STRINGLEFT(int, int)
{
    ECBase::ECString s;
    ECBase::ECString r;
    int n;
    if (!g_pVirtualMachine->StackPopString(&s))
        return -639;
    if (!g_pVirtualMachine->StackPopInteger(&n))
        return -639;
    r = ((ECBase::ECString*)&s)->Left(n);
    if (!g_pVirtualMachine->StackPushString(&r))
        return -638;
    return 0;
}
