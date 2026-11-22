#include <windows.h>
#undef small

// Supply the setters omitted from Command.h without changing its layout.
#define GetInteger(index) GetInteger(index); \
    void SetInteger(unsigned int, int); \
    void SetObject(unsigned int, unsigned int)
#define vector CommandSaveVector
#include "Command.h"
#undef vector
#undef GetInteger

// Keep the full Command in the pool API and isolate its legacy record.
#pragma push_macro("Command")
#define Command PoolCommandRecord
#define SetSequence __pragma(pop_macro("Command")) SetSequence
#include "CommandPool.h"
#undef SetSequence
class CAIMaster {
public:
    char pad0[0x6c];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    CAIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachine {
public:
    int StackPopObject(int* obj);
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int type, Command* cmd);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int COMMANDDEATHBLOW(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066E860
int ScriptCommand::COMMANDDEATHBLOW(int, int argc)
{
    CommandPool* self = (CommandPool*)this;
    int value = 0; int obj = -1;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    if (argc > 2) {
        if (g_pVirtualMachine->StackPopObject(&obj) == 0)
            return -639;
    }
    CAIMaster* master = g_clientExoApp->aiMaster;
    CommandPool* pool = master->commandHandler;
    Command* cmd = 0;
    argc = (int)cmd;
    if (pool != 0) {
        cmd = pool->New();
        argc = (int)cmd;
        if (cmd != 0) {
            CDataArrays* arr = new CDataArrays();
            arr->SetInteger(0, value);
            arr->SetObject(0, (unsigned int)obj);
            cmd->data = arr;
            cmd->SetType('&');
            cmd->isStatic = 1;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return -638;
    // The original caller also passes its saved this in ecx to this static callee.
    typedef void (__thiscall *ReleaseWithContext)(CommandPool*, void*);
    reinterpret_cast<ReleaseWithContext>(&CommandPool::ReleaseCommand)(self, &argc);
    return 0;
}



