#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad0[10];
    unsigned int size;
    wchar_t pad1[2];
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

extern std::wstring g_emptyString;

class CScriptEvent {
public:
    virtual ~CScriptEvent();
    void* GetResource(unsigned int index);
};

class ECResMan {
public:
    static bool IsValidResourceName(std::wstring* name, bool strictSingleDot);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, CScriptEvent** out);
    int StackPopInteger(int* value);
    int StackPushResource(std::wstring* value);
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
    int SETLOCATION(int, int);
    int GETEVENTRESOURCE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00659090
int ScriptCommand::GETEVENTRESOURCE(int, int)
{
    CScriptEvent* ev;
    int idx;
    std::wstring s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, &ev) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    s = *(std::wstring*)ev->GetResource(idx);
    if (s.size > 0)
    {
        if (!ECResMan::IsValidResourceName(&s, false))
            s = g_emptyString;
    }
    if (g_pVirtualMachine->StackPushResource(&s) == 0)
        return -638;
    if (ev != 0)
    {
        delete ev;
        ev = 0;
    }
    return 0;
}
