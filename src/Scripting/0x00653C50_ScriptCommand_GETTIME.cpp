#include "CClientExoApp.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class WorldTimer {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual double GetTotalSeconds();
};


extern CClientExoApp* g_clientExoApp;

int _ftol2_sse();



// FUNCTION: 0x00653C50
int ScriptCommand::GETTIME(int, int)
{
    int t = 0;
    if (g_clientExoApp != 0) {
        WorldTimer* w = (WorldTimer *)(g_clientExoApp->worldTimer);
        if (w != 0)
            t = (int)w->GetTotalSeconds();
    }
    int r = g_pVirtualMachine->StackPushInteger(t);
    return r != 0 ? 0 : -0x27e;
}
