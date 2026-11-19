#include <windows.h>

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetInteger(int, int);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int, CDataArrays**);
    int StackPopInteger(int*);
    int StackPushEngineStructure(int, CDataArrays*);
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
    int unk0;
    int mode;
};

// FUNCTION: 0x006507C0
int ScriptCommand::SETEVENTINTEGER(int, int)
{
    CDataArrays* cs;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &cs) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (cs != 0)
        cs->SetInteger(a, b);
    if (g_pVirtualMachine->StackPushEngineStructure(0, cs) == 0)
        return -638;
    if (cs != 0)
        delete cs;
    return 0;
}
