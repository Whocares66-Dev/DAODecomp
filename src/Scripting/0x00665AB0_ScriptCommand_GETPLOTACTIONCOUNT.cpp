#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushInteger(int value);
};

class ArmyControl {
public:
    int ForScript_GetPlotActionCount(unsigned int id);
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

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPLOTACTIONCOUNT(int, int);
};

// FUNCTION: 0x00665AB0
int ScriptCommand::GETPLOTACTIONCOUNT(int, int)
{
    int value = 0;
    unsigned int id;
    if (g_pVirtualMachine->StackPopInteger((int*)&id) == 0)
        return -639;
    CCModule* module = g_clientExoApp->GetModule();
    ArmyControl* army = module->armyControl;
    if (army != 0)
        value = army->ForScript_GetPlotActionCount(id);
    return g_pVirtualMachine->StackPushInteger(value) != 0 ? 0 : -638;
}
