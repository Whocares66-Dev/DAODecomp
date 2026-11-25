#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CClientExoApp {
public:
    int GetCreatureById(int id);
};
extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x00661430
int ScriptCommand::GETPACKAGE(int, int)
{
    int value = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int creature = g_clientExoApp->GetCreatureById(obj);
    if (creature != 0)
        value = *(int*)(creature + 0x7e8);
    if (g_pVirtualMachine->StackPushInteger(value) != 0)
        return 0;
    return -638;
}
