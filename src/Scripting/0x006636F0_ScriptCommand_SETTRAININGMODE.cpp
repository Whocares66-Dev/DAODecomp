#include <windows.h>

class TutorialControl;

class CCModule {
public:
    char pad0[0x498];
    TutorialControl* tutorialControl;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

class TutorialControl {
public:
    void ForScript_SetTrainingMode(int mode);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETTRAININGMODE(int, int);
};

// FUNCTION: 0x006636F0
int ScriptCommand::SETTRAININGMODE(int, int)
{
    int mode = 0;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -639;
    if (g_clientExoApp != 0) {
        if (g_clientExoApp->GetModule() != 0) {
            if (g_clientExoApp->GetModule()->tutorialControl != 0) {
                CCModule* m = g_clientExoApp->GetModule();
                m->tutorialControl->ForScript_SetTrainingMode(mode);
            }
        }
    }
    return 0;
}
