#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

#include <LocString.h>



// FUNCTION: 0x00650680
int ScriptCommand::GETSTRINGBYSTRID(int, int)
{
    int id = 0;
    if (g_pVirtualMachine->StackPopInteger(&id) == 0)
        return -639;
    LocString s(id);
    void* text = s.GetText();
    if (g_pVirtualMachine->StackPushString((ECBase::ECString*)text) == 0)
        return -638;
    return 0;
}
