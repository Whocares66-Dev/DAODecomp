#include "AIMaster.h"
#include "CScriptEvent.h"
#include "CClientExoApp.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "EC/WorldTimer.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"


extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x00657F30
int ScriptCommand::DELAYEVENT(int, int argc)
{
    float seconds;
    int objId;
    CScriptEvent* obj;
    if (g_pVirtualMachine->StackPopFloat(&seconds) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&obj) == 0)
        return -639;
    ECBase::ECString name;
    if (argc >= 4) {
        if (g_pVirtualMachine->StackPopString(&name) == 0)
            return -639;
    }
    CGameObject* id = g_clientExoApp->GetGameObjectById(objId);
    AIMaster* ai = 0;
    if (id != 0)
        ai = g_clientExoApp->aiMaster;
    if (id == 0 || ai == 0) {
        if (obj != 0) {
            delete obj;
            obj = 0;
        }
    } else {
        if (name.size() != 0 && obj != 0)
            obj->ownScript = name;
        EC::WorldTimer* wt = g_clientExoApp->worldTimer;
        int days = wt->SecondsToDays(seconds);
        wt = g_clientExoApp->worldTimer;
        int ms = wt->SecondsToDayMilliseconds(seconds);
        ai->AddEventDeltaTime(days, ms, this->selfId, objId, 10, (int)obj);
        obj = 0;
    }
    return 0;
}
