#include <windows.h>

class CDataArrays {
public:
    CDataArrays();
    void SetObject(int index, int value);
    int unk[8];
};

class Command {
public:
    void SetType(unsigned char t);
    int unk0;
    CDataArrays* data;
};

class CommandPool {
public:
    Command* New();
    void ReleaseCommand(void* command);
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
        current.value = pool->New();
        rel[0] = current.value;
        CDataArrays* arr = new CDataArrays();
        arr->SetObject(0, obj);
        current.value->SetType(9);
        current.value->data = arr;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (int)current.value) == 0)
        return -638;
    ((CommandPool*)self)->ReleaseCommand(rel);
    return 0;
}
