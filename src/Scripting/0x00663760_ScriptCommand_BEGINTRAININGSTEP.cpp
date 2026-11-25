#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class TutorialControl {
public:
    void ForScript_BeginTrainingStep(int a, int b, int c);
};

#include "CCModule.h"


class CClientExoApp {
public:
    CCModule* GetModule();
};
extern CClientExoApp* g_clientExoApp;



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
        g_clientExoApp->GetModule()->field_0x498 != 0) {
        CCModule* m = g_clientExoApp->GetModule();
        m->field_0x498->ForScript_BeginTrainingStep(a, b, c);
    }
    return 0;
}
