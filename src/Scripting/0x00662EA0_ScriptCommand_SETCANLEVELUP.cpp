#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CCCreature {
public:
    void UpdateCanLevelUp();
};

#include "CClientExoApp.h"




// FUNCTION: 0x00662EA0
int ScriptCommand::SETCANLEVELUP(int, int count)
{
    void* obj = (void*)-1;
    if (g_pVirtualMachine->StackPopObject((int *)&obj) == 0)
        return -639;
    if (count >= 2 && g_pVirtualMachine->StackPopInteger(&count) == 0)
        return -639;
    CCCreature* c = g_clientExoApp->GetCreatureById((unsigned int)obj);
    if (c != 0)
        c->UpdateCanLevelUp();
    return 0;
}
