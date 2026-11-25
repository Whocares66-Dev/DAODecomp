#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CClientExoApp.h"
#include "CCCreature.h"

// FUNCTION: 0x00660A20
int ScriptCommand::ISHERO(int, int)
{
    int objId;
    CCObject* obj;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int r = 0;
    obj = g_clientExoApp->GetObjectById(objId);
    if (obj != 0) {
        if (obj->GetCreature() != 0) {
            if (obj->GetCreature()->charType == 1)
                r = 1;
        }
    }
    return g_pVirtualMachine->StackPushInteger(r) != 0 ? 0 : -638;
}
