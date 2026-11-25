#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include "ECBase/ECString.h"
#include <windows.h>



// FUNCTION: 0x006D3550
int ClientScriptCommand::STRINGTOFLOAT(int id, int nArgs)
{
    ECBase::ECString s;
    if (!g_VirtualMachine->StackPopString(&s))
        return -0x27f;
    float f = ((ECBase::ECString*)&s)->WideToFloat();
    if (g_VirtualMachine->StackPushFloat(f) == 0)
        return -0x27e;
    return 0;
}
