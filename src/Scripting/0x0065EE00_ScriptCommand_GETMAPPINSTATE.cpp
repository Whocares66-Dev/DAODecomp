#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class WayPoint {
public:
    char pad0[0x444];
    int mapPinState;
};

class CClientExoApp {
public:
    WayPoint* GetWayPointById(int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETMAPPINSTATE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065EE00
int ScriptCommand::GETMAPPINSTATE(int, int)
{
    int obj;
    int state = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    WayPoint* wp = g_clientExoApp->GetWayPointById(obj);
    if (wp != 0)
        state = wp->mapPinState;
    return g_pVirtualMachine->StackPushInteger(state) != 0 ? 0 : -638;
}
