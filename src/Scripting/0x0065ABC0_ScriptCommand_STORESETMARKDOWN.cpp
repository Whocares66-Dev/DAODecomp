#include "Store.h"
#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>


#include "CClientExoApp.h"


// FUNCTION: 0x0065ABC0
int ScriptCommand::STORESETMARKDOWN(int, int)
{
    int objId;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    int value = -1;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCObject* obj = g_clientExoApp->GetObjectById(objId);
    if (obj == 0)
        return 0;
    Store* o = obj->vf50();
    if (o == 0)
        return 0;
    o->markDown.Set(value);
    return 0;
}
