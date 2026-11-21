#include <windows.h>

class CDataArrays {
public:
    int pad[8];
    CDataArrays();
    void SetInteger(int index, int value);
    void SetObject(int index, void* obj);
};

class Command {
public:
    int unk0;
    CDataArrays* data;
    int unk8;
    int isStatic;
    void SetType(unsigned char t);
};

class CommandPool {
public:
    Command* New();
    void ReleaseCommand(void* command);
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
            arr->SetObject(0, (void*)obj);
            cmd->data = arr;
            cmd->SetType('&');
            cmd->isStatic = 1;
        }
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return -638;
    self->ReleaseCommand(&argc);
    return 0;
}
