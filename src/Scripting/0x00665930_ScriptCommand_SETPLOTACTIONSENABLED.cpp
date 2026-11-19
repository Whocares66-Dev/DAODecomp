#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ArmyControl;

class ScriptBackend {
public:
    void ForScript_SetPlotActionsEnabled(bool enabled);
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

class ScriptCommand {
public:
    int SETPLOTACTIONSENABLED(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00665930
int ScriptCommand::SETPLOTACTIONSENABLED(int, int)
{
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCModule* module = g_clientExoApp->GetModule();
    if (module->armyControl != 0)
        ((ScriptBackend*)module->armyControl)->ForScript_SetPlotActionsEnabled(value != 0);
    return 0;
}
