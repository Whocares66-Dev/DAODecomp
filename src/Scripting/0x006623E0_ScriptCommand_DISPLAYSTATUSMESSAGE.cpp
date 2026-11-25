#include "CClientExoApp.h"
#include "IGUISystem.h"
#include "ECBase/ECString.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"

// FUNCTION: 0x006623E0
int ScriptCommand::DISPLAYSTATUSMESSAGE(int, int)
{
    ECBase::ECString s;
    int v = 0xffffff;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&v) == 0)
        return -639;
    g_clientExoApp->guiSystem->DisplayStatusMessage(&s, v);
    return 0;
}
