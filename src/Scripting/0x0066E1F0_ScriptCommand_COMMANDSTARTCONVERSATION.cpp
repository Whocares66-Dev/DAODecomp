#include <windows.h>
#pragma push_macro("small")
#undef small
// Isolate auxiliary declarations that conflict between standalone headers.
#define CDataArrays CommandHeaderDataArrays
#include "Command.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"
#undef CDataArrays
#pragma pop_macro("small")
#define Command CommandPoolHeaderCommand
#define vector CommandPoolHeaderVector
#include "CommandPool.h"  // verified class header (tools/adopt.py)
#undef vector
#undef Command

class AIMaster {
public:
    char pad0[0x6c];
    CommandPool* pool;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
};

class CDataArrays {
public:
    char pad0[0x20];
    CDataArrays();
    void SetObject(int index, int value);
    void SetString(int index, ECBase::ECString* s);
};

class CVirtualMachine {
public:
    int StackPopObject(int* value);
    int StackPopResource(ECBase::ECString* value);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int unk0;
    int mode;
    int COMMANDSTARTCONVERSATION(int, int);
};

// FUNCTION: 0x0066E1F0
int ScriptCommand::COMMANDSTARTCONVERSATION(int, int argc)
{
    ECBase::ECString name;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    if (argc >= 2) {
        if (g_pVirtualMachine->StackPopResource(&name) == 0)
            return -639;
    }
    ECBase::ECString s(name);
    AIMaster* master = g_clientExoApp->aiMaster;
    Command* cmd = reinterpret_cast<Command*>(master->pool->New());
    Command* held = cmd;
    if (mode == 1) {
        CDataArrays* arr = new CDataArrays;
        arr->SetObject(0, obj);
        arr->SetString(0, &s);
        cmd->SetType(0x12);
        cmd->data = reinterpret_cast<CommandHeaderDataArrays*>(arr);
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (int)cmd) == 0)
        return -638;
    AIMaster* master2 = g_clientExoApp->aiMaster;
    CommandPool* p2 = master2->pool;
    ((CommandPool*)((char*)p2 + 4))->Release(reinterpret_cast<unsigned int*>(&held));
    return 0;
}
