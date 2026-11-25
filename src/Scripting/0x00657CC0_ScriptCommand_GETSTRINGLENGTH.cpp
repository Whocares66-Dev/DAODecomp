#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class ScriptCommand {
public:
    int GETSTRINGLENGTH(int, int);
};

// FUNCTION: 0x00657CC0
int ScriptCommand::GETSTRINGLENGTH(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPushInteger(s.size()) == 0)
        return -638;
    return 0;
}
