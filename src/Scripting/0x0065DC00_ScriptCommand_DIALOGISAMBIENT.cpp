#include "CClientExoApp.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x0065DC00
int ScriptCommand::DIALOGISAMBIENT(int, int)
{
    unsigned char b = g_clientExoApp->conversationAmbient;
    int r = g_pVirtualMachine->StackPushInteger(b != 0);
    return (r != 0) ? 0 : -638;
}
