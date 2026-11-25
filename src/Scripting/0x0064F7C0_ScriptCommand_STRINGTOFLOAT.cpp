#include "CVirtualMachine.h"
#include "ECBase/ECString.h"
#include <windows.h>

class ScriptCommand {
public:
    int STRINGTOFLOAT(int, int);
};

// FUNCTION: 0x0064F7C0
int ScriptCommand::STRINGTOFLOAT(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    float f = ((ECBase::ECString*)&s)->WideToFloat();
    if (g_pVirtualMachine->StackPushFloat(f) == 0)
        return -638;
    return 0;
}
