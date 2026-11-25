#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

#include "CClientExoApp.h"





// FUNCTION: 0x0065DBD0
int ScriptCommand::GETCONVERSATIONENTRYPARAMETER(int, int)
{
    int v = g_clientExoApp->conversationParameter;
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}
