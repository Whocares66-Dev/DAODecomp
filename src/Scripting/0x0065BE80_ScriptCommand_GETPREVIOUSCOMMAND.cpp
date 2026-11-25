#include "CVirtualMachine.h"
#include <windows.h>

class CCObject {
public:
    void* GetPreviousCommand();
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int GETPREVIOUSCOMMAND(int, int);
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065BE80
int ScriptCommand::GETPREVIOUSCOMMAND(int, int)
{
    int id = -1;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    void* prev = 0;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        prev = obj->GetPreviousCommand();
    int r = g_pVirtualMachine->StackPushEngineStructure(2, (void *)(int)prev);
    return r != 0 ? 0 : -638;
}
