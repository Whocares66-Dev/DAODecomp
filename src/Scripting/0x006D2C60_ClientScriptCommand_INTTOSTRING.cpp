#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <xstring>
#include "ECBase/ECString.h"



// FUNCTION: 0x006D2C60
int ClientScriptCommand::INTTOSTRING(int id, int nArgs)
{
    long value;
    if (g_VirtualMachine->StackPopInteger((int *)&value) == 0)
        return -0x27f;
    ECBase::ECString s(value, 0);
    if (g_VirtualMachine->StackPushString(&s) == 0) {
        return -0x27e;
    }
    return 0;
}
