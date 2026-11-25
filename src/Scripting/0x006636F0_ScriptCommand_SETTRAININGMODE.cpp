#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class TutorialControl;

class CCModule {
public:
    char pad0[0x498];
    TutorialControl* tutorialControl;
};

#include "CClientExoApp.h"




class TutorialControl {
public:
    void ForScript_SetTrainingMode(int mode);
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
