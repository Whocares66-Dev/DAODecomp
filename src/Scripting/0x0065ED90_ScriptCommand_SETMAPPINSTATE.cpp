#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCWayPoint {
public:
    void ForScript_SetMapPinState(int enabled);
};

class CClientExoApp {
public:
    int GetWayPointById(int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SETMAPPINSTATE(int, int);
};

// FUNCTION: 0x0065ED90
int ScriptCommand::SETMAPPINSTATE(int, int)
{
    int obj;
    int flag = 0;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCWayPoint* wp = (CCWayPoint*)g_clientExoApp->GetWayPointById(obj);
    if (wp != 0)
        wp->ForScript_SetMapPinState(flag != 0);
    return 0;
}
