#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CDataArrays {
public:
    virtual ~CDataArrays();
    void SetString(int index, std::wstring* value);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int, void*);
    int StackPopInteger(int*);
    int StackPopString(std::wstring* value);
    int StackPushEngineStructure(int, void*);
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
    int SETEVENTLOCATION(int, int);
    int SETEVENTSTRING(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00650BC0
int ScriptCommand::SETEVENTSTRING(int, int)
{
    std::wstring s;
    CDataArrays* arr;
    int idx;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &arr) == 0)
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
