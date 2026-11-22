#include <windows.h>
#include "CScriptLocation.h"  // verified class header (tools/adopt.py)
#pragma push_macro("small")
#undef small
// Keep the auxiliary data-array declaration separate from this header.
#define CDataArrays CommandHeaderDataArrays
#include "Command.h"  // verified class header (tools/adopt.py)
#undef CDataArrays
#pragma pop_macro("small")
// Isolate the standalone pool header's auxiliary declarations.
#define Command CommandPoolHeaderCommand
#define vector CommandPoolHeaderVector
#include "CommandPool.h"  // verified class header (tools/adopt.py)
#undef vector
#undef Command

namespace Math { __declspec(align(16)) struct Vector4f { float x, y, z, w; }; }
using Math::Vector4f;

class CDataArrays {
public:
    int pad[8];
    CDataArrays();
    void SetFlag(unsigned int index, int value);
    void SetVector(unsigned int index, Vector4f* value);
};

class AIMaster {
public:
    char pad0[0x6c];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

class Stub {
public:
    void NoOp();
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, CScriptLocation** out);
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, Command* b);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

void* operator_new(unsigned int size);
void __cdecl operator_delete(void* p);

class ScriptCommand {
public:
    int COMMANDMOVETOLOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066F080
int ScriptCommand::COMMANDMOVETOLOCATION(int, int argc)
{
    struct Defaults { Command* command; int flag; };
    Defaults defaults = Defaults();
    Command* cmd = defaults.command;
    Command* held = cmd;
    int mode = 1;
    int flag = defaults.flag;
    CScriptLocation* args;
    CommandPool* self = (CommandPool*)this;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &args) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&mode) == 0)
        return -639;
    if (argc > 2) {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return -639;
    }
    AIMaster* master = g_clientExoApp->aiMaster;
    CommandPool* pool = master->commandHandler;
    if (pool != 0) {
        cmd = reinterpret_cast<Command*>(pool->New());
        held = cmd;
        CDataArrays* arr = new CDataArrays();
        arr->SetFlag(1, mode);
        arr->SetFlag(10, flag);
        Vector4f v1;
        v1.x = args->position.x;
        v1.y = args->position.y;
        v1.z = args->position.z;
        arr->SetVector(0, &v1);
        Vector4f v2;
        v2.x = args->orientation.x;
        v2.y = args->orientation.y;
        v2.z = args->orientation.z;
        arr->SetVector(1, &v2);
        cmd->SetType(0x14);
        cmd->data = reinterpret_cast<CommandHeaderDataArrays*>(arr);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return -638;
    if (args != 0) {
        CScriptLocation* deleting = args;
        reinterpret_cast<Stub*>(deleting)->NoOp();
        operator_delete(deleting);
        args = 0;
    }
    typedef void (__thiscall *ReleaseCommandMethod)(CommandPool*, void*);
    reinterpret_cast<ReleaseCommandMethod>(&CommandPool::ReleaseCommand)(self, &held);
    return 0;
}
