#include <windows.h>

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetVector(unsigned int index, void* value);
};

__declspec(align(16)) struct Vec4f {
    float x;
    float y;
    float z;
    float w;
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int, void*);
    int StackPopInteger(int*);
    int StackPushEngineStructure(int, void*);
};

extern CVirtualMachine* g_pVirtualMachine;

class StubBase {
public:
    void NoOp();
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
    int unk0;
    int mode;
};

// FUNCTION: 0x006585F0
int ScriptCommand::SETEVENTLOCATION(int, int)
{
    CDataArrays* arr;
    StubBase* pos = 0;
    int idx;
    Vec4f vec;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &arr) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &pos) == 0)
        return -639;
    vec.x = ((Vec4f*)pos)->x;
    vec.y = ((Vec4f*)pos)->y;
    vec.z = ((Vec4f*)pos)->z;
    arr->SetVector(idx, &vec);
    if (g_pVirtualMachine->StackPushEngineStructure(0, arr) == 0)
        return -638;
    if (arr != 0)
        delete arr;
    if (pos != 0) {
        StubBase* p = pos;
        p->NoOp();
        operator delete(p);
    }
    return 0;
}
