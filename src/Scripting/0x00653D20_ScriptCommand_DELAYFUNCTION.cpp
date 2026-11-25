#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "EC/WorldTimer.h"  // verified class header (tools/adopt.py)

namespace EC {

}

class AIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int a3, int a4, int a5, int a6);
};



#include "CClientExoApp.h"




// FUNCTION: 0x00653D20
int ScriptCommand::DELAYFUNCTION(int, int)
{
    float f;
    int cmd = 0;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopCommand((CVirtualMachineScript **)&cmd) == 0)
        return -639;
    if (g_clientExoApp->GetGameObjectById(selfId) != 0) {
        EC::WorldTimer* wt = g_clientExoApp->worldTimer;
        int days = wt->SecondsToDays(f);
        EC::WorldTimer* wt2 = g_clientExoApp->worldTimer;
        int ms = wt2->SecondsToDayMilliseconds(f);
        g_clientExoApp->aiMaster->AddEventDeltaTime(days, ms, selfId, selfId, 1, cmd);
    }
    return 0;
}
