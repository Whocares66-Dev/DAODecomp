#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptBackend {
public:
    void ForScript_SetPlotActionCount(unsigned int id, unsigned int count);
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

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETPLOTACTIONCOUNT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00665A50
int ScriptCommand::SETPLOTACTIONCOUNT(int, int)
{
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    CCModule* m = g_clientExoApp->GetModule();
    if (m->armyControl != 0) {
        m->armyControl->ForScript_SetPlotActionCount(a, b);
    }
    return 0;
}
