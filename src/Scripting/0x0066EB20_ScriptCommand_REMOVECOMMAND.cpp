#include <windows.h>
#include "CommandPool.h"  // verified class header (tools/adopt.py)

class CCObject {
public:
    void ForScript_RemoveCommand(unsigned short id);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopEngineStructure(int type, unsigned short** out);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int REMOVECOMMAND(int, int);
};

// FUNCTION: 0x0066EB20
int ScriptCommand::REMOVECOMMAND(int, int)
{
    unsigned int obj;
    unsigned short* cmd;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopEngineStructure(2, &cmd) == 0)
        return -639;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0)
        o->ForScript_RemoveCommand(*cmd);
    CommandPool* pool = (CommandPool*)this;
    typedef void (__thiscall *ReleaseCommandCall)(CommandPool*, void*);
    reinterpret_cast<ReleaseCommandCall>(&CommandPool::ReleaseCommand)(pool, &cmd);
    return 0;
}
