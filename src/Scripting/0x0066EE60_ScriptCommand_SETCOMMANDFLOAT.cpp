#include <windows.h>
#include "CommandPool.h"  // verified class header (tools/adopt.py)

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetFloat(int, float);
};

class EngineStructure {
public:
    int unk0;
    CDataArrays* data;
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int, EngineStructure**);
    int StackPopFloat(float*);
    int StackPopInteger(int*);
    int StackPushEngineStructure(int, EngineStructure*);
};

extern CVirtualMachine* g_pVirtualMachine;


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
    int unk0;
    int mode;
};

// FUNCTION: 0x0066EE60
int ScriptCommand::SETCOMMANDFLOAT(int, int)
{
    EngineStructure* cs;
    float f;
    int idx;
    f = 0.0f;
    cs = 0;
    idx = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(2, &cs) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (cs != 0)
        cs->data->SetFloat(idx, f);
    if (g_pVirtualMachine->StackPushEngineStructure(2, cs) == 0)
        return -638;
    reinterpret_cast<void (__thiscall *)(CommandPool*, void*)>(&CommandPool::ReleaseCommand)(reinterpret_cast<CommandPool*>(this), &cs);
    return 0;
}
