#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include "CCItem.h"
#include <windows.h>


#include "CClientExoApp.h"

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0065E330
int ScriptCommand::SETITEMABILITYID(int, int)
{
    int id = -1;
    int value = 0;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    CCItem* item = g_clientExoApp->GetItemById(id);
    if (item != 0)
        item->SetAbilityId(value);
    return 0;
}
