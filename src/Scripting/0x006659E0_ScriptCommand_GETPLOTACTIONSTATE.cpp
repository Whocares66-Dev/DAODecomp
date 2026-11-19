#include <windows.h>

class ScriptBackend {
public:
    unsigned int ForScript_GetPlotActionState(unsigned int id);
};

class CCModule {
public:
    char pad0[0x494];
    ScriptBackend* armyControl;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLOTACTIONSTATE(int, int);
};

// FUNCTION: 0x006659E0
int ScriptCommand::GETPLOTACTIONSTATE(int, int)
{
    unsigned int id;
    unsigned int result = 0;
    if (g_pVirtualMachine->StackPopInteger((int*)&id) == 0)
        return -639;
    CCModule* module = g_clientExoApp->GetModule();
    if (module->armyControl != 0)
        result = module->armyControl->ForScript_GetPlotActionState(id);
    return g_pVirtualMachine->StackPushInteger(result) ? 0 : -638;
}
