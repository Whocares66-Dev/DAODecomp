#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>

class MapLocation {
public:
    void SetStatus(int status, bool flag);
};

class CClientExoApp {
public:
    MapLocation* GetMapLocationById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;



// FUNCTION: 0x0066DC90
int ScriptCommand::SETWORLDMAPLOCATIONSTATUS(int argc, int argCount)
{
    int obj;
    int status;
    int flagInt;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&status) == 0)
        return -639;
    flagInt = 0;
    if (argCount > 2) {
        if (g_pVirtualMachine->StackPopInteger(&flagInt) == 0)
            return -639;
    }
    bool flag = flagInt != 0;
    MapLocation* loc = g_clientExoApp->GetMapLocationById(obj);
    if (loc != 0)
        loc->SetStatus(status, flag);
    return 0;
}
