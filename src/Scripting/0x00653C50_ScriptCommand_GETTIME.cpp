#include "EC/WorldTimer.h"
#include "CClientExoApp.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



extern CClientExoApp* g_clientExoApp;

int _ftol2_sse();



// FUNCTION: 0x00653C50
int ScriptCommand::GETTIME(int, int)
{
    int t = 0;
    if (g_clientExoApp != 0) {
        EC::WorldTimer* w = g_clientExoApp->worldTimer;
        if (w != 0)
            t = (int)w->GetTotalSeconds();
    }
    int r = g_pVirtualMachine->StackPushInteger(t);
    return r != 0 ? 0 : -0x27e;
}
