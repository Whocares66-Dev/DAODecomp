#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class ArmyControl {
public:
    void ForScript_SetPlotActionState(int, int);
};

class CCModule {
public:
    char pad0[0x494];
    ArmyControl* armyControl;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00665980
int ScriptCommand::SETPLOTACTIONSTATE(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCModule* m = g_clientExoApp->GetModule();
    if (m->armyControl != 0)
        m->armyControl->ForScript_SetPlotActionState(a, b);
    return 0;
}
