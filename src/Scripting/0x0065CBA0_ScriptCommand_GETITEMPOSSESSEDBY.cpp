#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

namespace SmartData {
class Attribute {
public:
    void* Get();
};
}

class ItemPossessor {
public:
    virtual void* vf00();
    virtual void* vf04(std::wstring* name);
};

class CClientExoApp {
public:
    void* GetItemPossessorById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopString(std::wstring* value);
    int StackPushObject(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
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
    int PLAYOVERLAYANIMATION(int, int);
    int SETEVENTINTEGER(int, int);
    int SETCOMMANDFLOAT(int, int);
    int SETEVENTLOCATION(int, int);
    int SETEVENTSTRING(int, int);
    int SETEVENTRESOURCE(int, int);
    int GETITEMPOSSESSEDBY(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065CBA0
int ScriptCommand::GETITEMPOSSESSEDBY(int, int)
{
    int id = -1;
    std::wstring s;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    int result = -1;
    if (mode == 1)
    {
        ItemPossessor* p = (ItemPossessor*)g_clientExoApp->GetItemPossessorById(id);
        if (p != 0)
        {
            void* r = p->vf04(&s);
            if (r != 0)
            {
                SmartData::Attribute* a = (SmartData::Attribute*)((char*)r + 4);
                result = (int)a->Get();
            }
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return -638;
    return 0;
}
