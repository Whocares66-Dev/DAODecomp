#include <windows.h>
// The standalone Command header omits the setters used below.
#pragma push_macro("small")
#undef small
#define CDataArrays CommandHeaderDataArrays
#include "Command.h"  // verified class header (tools/adopt.py)
#undef CDataArrays
#pragma pop_macro("small")
// Isolate the pool header's abbreviated auxiliary declarations.
#define Command CommandPoolHeaderCommand
#define vector CommandPoolHeaderVector
// The pool also has a thiscall ReleaseCommand overload for a command slot.
#define New() New(); void ReleaseCommand(unsigned int*)
#include "CommandPool.h"  // verified class header (tools/adopt.py)
#undef New
#undef vector
#undef Command

__declspec(align(16)) struct Vec3f {
    float x;
    float y;
    float z;
    float w;
};

class Stub {
public:
    float a0;
    float a1;
    float a2;
    int p0;
    float b0;
    float b1;
    float b2;
    int p1;
    int c;
    void NoOp();
};

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void SetVector(unsigned int index, Vec3f* value);
    void SetFlag(int index, int flag);
    void SetObject(int index, int value);
};

class CVirtualMachine {
public:
    int StackPopEngineStructure(int a, Stub** out);
    int StackPushEngineStructure(int a, Command* b);
};

extern CVirtualMachine* g_pVirtualMachine;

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

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int RANDOM(int, int);
    int COMMANDJUMPTOLOCATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00670010
int ScriptCommand::COMMANDJUMPTOLOCATION(int, int)
{
    CommandPool* handler;
    {
        AIMaster* master = g_clientExoApp->aiMaster;
        handler = master->commandHandler;
    }
    Stub* params;
    Command* cmd = 0;
    Command* cmds[1];
    ScriptCommand* self = this;
    cmds[0] = cmd;
    if (g_pVirtualMachine->StackPopEngineStructure(1, &params) == 0)
        return -639;
    if (handler != 0) {
        cmd = reinterpret_cast<Command*>(handler->New());
        cmds[0] = cmd;
        CDataArrays* arrays = new CDataArrays();
        Vec3f v1;
        v1.x = params->a0;
        v1.y = params->a1;
        v1.z = params->a2;
        arrays->SetVector(0, &v1);
        Vec3f v2;
        v2.x = params->b0;
        v2.y = params->b1;
        v2.z = params->b2;
        arrays->SetVector(1, &v2);
        arrays->SetFlag(0, 1);
        arrays->SetObject(0, params->c);
        cmd->SetType(10);
        cmd->data = reinterpret_cast<CommandHeaderDataArrays*>(arrays);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return -638;
    if (params != 0) {
        Stub* p = params;
        p->NoOp();
        delete p;
        params = 0;
    }
    ((CommandPool*)self)->ReleaseCommand(reinterpret_cast<unsigned int*>(cmds));
    return 0;
}
