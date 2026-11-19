#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptBackend {
public:
    void ForScript_SetPlotActionSet(int value);
};

class CCModule {
public:
    int pad0[0x494 / 4];
    ScriptBackend* armyControl;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETPLOTACTIONSET(int, int);
};

// FUNCTION: 0x006658E0
int ScriptCommand::SETPLOTACTIONSET(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCModule* module = g_clientExoApp->GetModule();
    if (module->armyControl != 0)
        module->armyControl->ForScript_SetPlotActionSet(value);
    return 0;
}
