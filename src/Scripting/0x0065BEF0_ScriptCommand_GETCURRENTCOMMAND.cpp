#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

#include "CClientExoApp.h"
#include "CCObject.h"

extern CClientExoApp* g_clientExoApp;




// FUNCTION: 0x0065BEF0
int ScriptCommand::GETCURRENTCOMMAND(int, int)
{
    int obj;
    int esi = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    CCObject* o = (CCObject*)g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        esi = o->GetCurrentCommand();
    return g_pVirtualMachine->StackPushEngineStructure(2, (void *)esi) != 0 ? 0 : -638;
}
