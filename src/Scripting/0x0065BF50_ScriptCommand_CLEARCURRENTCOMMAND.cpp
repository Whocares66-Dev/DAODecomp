#include <windows.h>

class CCObject {
public:
    void ClearCurrentCommand(int, int, int, int);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int CLEARCURRENTCOMMAND(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065BF50
int ScriptCommand::CLEARCURRENTCOMMAND(int, int)
{
    unsigned int id;
    CCObject* obj;
    if (g_pVirtualMachine->StackPopObject(&id) == 0)
        return -639;
    obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0)
        obj->ClearCurrentCommand(-2, 0, 1, 0);
    return 0;
}
