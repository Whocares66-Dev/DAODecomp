#include "ClientScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



#include <CCPlaceable.h>

class CClientExoApp {
public:
    CCPlaceable* GetPlaceableById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x006D78C0
int ClientScriptCommand::SETPLACEABLESTATE(int commandId, int argumentCount)
{
    int obj;
    int state;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&state) == 0)
        return -0x27f;
    CCPlaceable* p = g_clientExoApp->GetPlaceableById((unsigned int)obj);
    if (p != 0)
        p->ForScript_SetPlaceableState(state, 0);
    return 0;
}
