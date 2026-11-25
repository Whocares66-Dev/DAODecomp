#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetString(int index, ECBase::ECString* value);
};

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
    int PLAYOVERLAYANIMATION(int, int);
    int SETEVENTINTEGER(int, int);
    int SETCOMMANDFLOAT(int, int);
    int SETEVENTLOCATION(int, int);
    int SETEVENTSTRING(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00650BC0
int ScriptCommand::SETEVENTSTRING(int, int)
{
    ECBase::ECString s;
    CDataArrays* arr;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&arr) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    arr->SetString(idx, &s);
    if (g_pVirtualMachine->StackPushEngineStructure(0, arr) == 0)
        return -638;
    if (arr != 0)
        delete arr;
    return 0;
}
