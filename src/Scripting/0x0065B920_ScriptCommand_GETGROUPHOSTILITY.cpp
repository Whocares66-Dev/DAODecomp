#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class GroupHostility {
public:
    int ForScript_GetGroupHostility(unsigned int a, unsigned int b);
};

#include "CClientExoApp.h"




// FUNCTION: 0x0065B920
int ScriptCommand::GETGROUPHOSTILITY(int, int)
{
    int value = 0;
    int b;
    int a;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    GroupHostility* gh = g_clientExoApp->groupHostility;
    if (gh != 0)
        value = gh->ForScript_GetGroupHostility(a, b);
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
