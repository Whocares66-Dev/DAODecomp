#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class TutorialControl;

#include "CCModule.h"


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
            if (g_clientExoApp->GetModule()->field_0x498 != 0) {
                CCModule* m = g_clientExoApp->GetModule();
                m->field_0x498->ForScript_SetTrainingMode(mode);
            }
        }
    }
    return 0;
}
