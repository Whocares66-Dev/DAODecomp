#include <windows.h>

class CCObject {
public:
    int GetCommandByIndex(unsigned short param_1);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, int b);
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
    int unk0;
    int mode;
};

// FUNCTION: 0x0065BFA0
int ScriptCommand::GETCOMMANDBYINDEX(int, int)
{
    unsigned int objId;
    int b = 0;
    int idx = 0;
    CCObject* obj;
    if (g_pVirtualMachine->StackPopObject(&objId) == 0)
        return -639;
    obj = g_clientExoApp->GetObjectById(objId);
    if (g_pVirtualMachine->StackPopInteger(&idx) == 0)
        return -639;
    if (obj != 0)
        b = obj->GetCommandByIndex((unsigned short)idx);
    if (g_pVirtualMachine->StackPushEngineStructure(2, b) != 0)
        return 0;
    return -638;
}
