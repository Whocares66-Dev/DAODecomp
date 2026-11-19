#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class ScriptBackend {
public:
    virtual ~ScriptBackend();
    void ForScript_SetEventResource(unsigned int index, std::wstring* value);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int, void*);
    int StackPopInteger(int*);
    int StackPopResource(std::wstring* value);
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
    int SETEVENTRESOURCE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006591D0
int ScriptCommand::SETEVENTRESOURCE(int, int)
{
    ScriptBackend* backend;
    int idx;
    std::wstring s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &backend) == 0)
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
