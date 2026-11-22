#include <windows.h>
#include <new>
#pragma push_macro("small")
#undef small
// Keep the header's auxiliary data-array declaration separate from its setter interface.
#define CDataArrays CommandHeaderDataArrays
#include "Command.h"  // verified class header (tools/adopt.py)
#undef CDataArrays
#pragma pop_macro("small")
// CommandPool carries older auxiliary declarations; isolate them from Command.h.
#define Command CommandPoolHeaderCommand
#define vector CommandPoolHeaderVector
#include "CommandPool.h"  // verified class header (tools/adopt.py)
#undef vector
#undef Command

class CDataArrays {
public:
    char pad0[0x20];
    CDataArrays();
    void SetInteger(int index, int value);
};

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

class CVirtualMachine {
public:
    int StackPopFloat(float* value);
    int StackPushEngineStructure(int a, int b);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int COMMANDWAIT(int, int);
    int unk0;
    int mode;
};

struct WaitCommand { Command* value; };
__forceinline WaitCommand EmptyCommand() { return WaitCommand(); }

// FUNCTION: 0x0066FDB0
int ScriptCommand::COMMANDWAIT(int, int)
{
    CAIMaster* master = g_clientExoApp->aiMaster;
    CommandPool* handler = master->commandHandler;
    WaitCommand current = EmptyCommand();
    Command* saved = current.value;
    float f;
    if (g_pVirtualMachine->StackPopFloat(&f) == 0)
        return -639;
    if (handler != 0) {
        current.value = reinterpret_cast<Command*>(handler->New());
        saved = current.value;
        CDataArrays* data = new CDataArrays();
        if (f <= 0.0f)
            f = 0.0f;
        int ms = (int)(f * 1000.0);
        data->SetInteger(0, ms);
        current.value->SetType(13);
        current.value->data = reinterpret_cast<CommandHeaderDataArrays*>(data);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (int)current.value) == 0) return -638;
    {
        // The original caller also supplied ECX; ReleaseCommand consumes only its stack argument.
        typedef void (__fastcall *ReleaseCall)(void*, void*, void*);
        reinterpret_cast<ReleaseCall>(&CommandPool::ReleaseCommand)(this, &saved, &saved);
        return 0;
    }
    return -638;
}

