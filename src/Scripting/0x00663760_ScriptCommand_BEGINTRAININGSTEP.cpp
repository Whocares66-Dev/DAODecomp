#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

class TutorialControl {
public:
    void ForScript_BeginTrainingStep(int a, int b, int c);
};

class CCModule {
public:
    char pad0[0x498];
    TutorialControl* tutorialControl;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int BEGINTRAININGSTEP(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00663760
int ScriptCommand::BEGINTRAININGSTEP(int, int argc)
{
    int a;
    int b;
    int c;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    c = 0;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&c) == 0)
        return -639;
    if (g_clientExoApp != 0 && g_clientExoApp->GetModule() != 0 &&
        g_clientExoApp->GetModule()->tutorialControl != 0) {
        CCModule* m = g_clientExoApp->GetModule();
        m->tutorialControl->ForScript_BeginTrainingStep(a, b, c);
    }
    return 0;
}
