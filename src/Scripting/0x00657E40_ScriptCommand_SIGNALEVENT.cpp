#include "AIMaster.h"
#include "CScriptEvent.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>


#include "CClientExoApp.h"


// FUNCTION: 0x00657E40
int ScriptCommand::SIGNALEVENT(int, int argc)
{
    int id;
    CScriptEvent* st;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&st) == 0)
        return -639;
    if (argc > 2 && g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    if (g_clientExoApp->GetGameObjectById(id) != 0) {
        AIMaster* ai = g_clientExoApp->aiMaster;
        if (ai != 0) {
            if (flag == 0) {
                ai->AddEventDeltaTime(0, 0, this->selfId, id, 10, (int)st);
                return 0;
            }
            ai->DeliverNow(this->selfId, id, 10, st);
            return 0;
        }
    }
    if (st != 0)
        delete st;
    return 0;
}
