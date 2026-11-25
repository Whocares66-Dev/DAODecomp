#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class CScriptEvent {
public:
    virtual ~CScriptEvent();
    void ForScript_SetEventResource(unsigned int index, ECBase::ECString* value);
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
    int SETEVENTRESOURCE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006591D0
int ScriptCommand::SETEVENTRESOURCE(int, int)
{
    CScriptEvent* backend;
    int idx;
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&backend) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopResource(&s) == 0)
        return -639;
    backend->ForScript_SetEventResource(idx, &s);
    if (g_pVirtualMachine->StackPushEngineStructure(0, backend) == 0)
        return -638;
    if (backend != 0)
    {
        delete backend;
        backend = 0;
    }
    return 0;
}
