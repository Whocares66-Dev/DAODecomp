#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class CCPlayer {
public:
    int ForScript_GetPlayTime();
};

#include "CClientExoApp.h"





// FUNCTION: 0x00666B40
int ScriptCommand::GETTIMEPLAYEDSECOND(int, int)
{
    int t = -1;
    if (g_clientExoApp != 0) {
        CCPlayer* p = g_clientExoApp->player;
        if (p != 0)
            t = p->ForScript_GetPlayTime();
    }
    int r = g_pVirtualMachine->StackPushInteger(t);
    return (r != 0) ? 0 : -638;
}
