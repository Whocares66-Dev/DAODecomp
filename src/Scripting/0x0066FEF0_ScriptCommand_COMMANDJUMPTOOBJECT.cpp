#include <windows.h>
#pragma push_macro("small")
#undef small
#define CDataArrays CommandHeaderDataArrays
#include "Command.h"  // verified class header (tools/adopt.py)
#undef CDataArrays
#pragma pop_macro("small")
#define Command CommandPoolHeaderCommand
#define vector CommandPoolHeaderVector
#include "CommandPool.h"  // verified class header (tools/adopt.py)
#undef vector
#undef Command

class CDataArrays {
public:
    CDataArrays();
    void SetObject(int index, int value);
    int unk[8];
};

class AIMaster {
public:
    char pad[0x6c];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    char pad[0x1ac];
    AIMaster* aiMaster;
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPushEngineStructure(int a, int b);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int COMMANDJUMPTOOBJECT(int, int);
    int unk0;
    int mode;
};

struct JumpCommand { Command* value; };
__forceinline JumpCommand EmptyCommand() { return JumpCommand(); }
// FUNCTION: 0x0066FEF0
int ScriptCommand::COMMANDJUMPTOOBJECT(int, int)
{
    CommandPool* pool;
    { AIMaster* master = g_clientExoApp->aiMaster; pool = master->commandHandler; }
    int obj;
    JumpCommand current = EmptyCommand();
    Command* rel[1];
    ScriptCommand* self = this;
    rel[0] = current.value;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (pool != 0) {
        current.value = reinterpret_cast<Command*>(pool->New());
        rel[0] = current.value;
        CDataArrays* arr = new CDataArrays();
        arr->SetObject(0, obj);
        current.value->SetType(9);
        current.value->data = reinterpret_cast<CommandHeaderDataArrays*>(arr);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (int)current.value) == 0)
        return -638;
    reinterpret_cast<void (__thiscall *)(CommandPool*, void*)>(&CommandPool::ReleaseCommand)((CommandPool*)self, rel);
    return 0;
}
