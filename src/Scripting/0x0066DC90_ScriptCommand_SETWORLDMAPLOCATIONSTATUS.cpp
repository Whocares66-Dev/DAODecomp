#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class MapLocation {
public:
    void SetStatus(int status, bool flag);
};

class CClientExoApp {
public:
    MapLocation* GetMapLocationById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int RANDOM(int, int);
    int SETCONTROLLABLE(int, int);
    int SETROAMRADIUS(int, int);
    int GETITEMMATERIALPROGRESSION(int, int);
    int GETPREVIOUSCOMMAND(int, int);
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int GETCOMMANDBYINDEX(int, int);
    int SETWORLDMAPLOCATIONSTATUS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066DC90
int ScriptCommand::SETWORLDMAPLOCATIONSTATUS(int argc, int argCount)
{
    unsigned int obj;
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
