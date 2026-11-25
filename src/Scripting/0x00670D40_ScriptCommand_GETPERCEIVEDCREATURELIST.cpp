#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "ScriptArray.h"
#include "ECBase/ECDynArray.h"
#include "CClientExoApp.h"
#include "CCCreature.h"

// FUNCTION: 0x00670D40
int ScriptCommand::GETPERCEIVEDCREATURELIST(int commandId, int argumentCount)
{
    int objectId;
    int mode;
    if (g_pVirtualMachine->StackPopObject(&objectId) == 0)
        return -0x27f;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -0x27f;
    ECBase::ECDynArray<unsigned int> list;
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        if (obj->GetCreature() != 0) {
            list = obj->GetCreature()->ForScript_GetPerceivedCreatureList(mode);
        }
    }
    ScriptArray* arr = new ScriptArray(&list);
    if (g_pVirtualMachine->StackPushArray(arr) == 0)
        return -0x27e;
    delete arr;
    return 0;
}
