#include <windows.h>

class CDataArrays {
public:
    int pad0[8];
    CDataArrays();
    void SetInteger(int index, int value);
};

class Command {
public:
    int unk0;
    CDataArrays* data;
    void SetType(unsigned char t);
};

class CommandPool {
public:
    Command* New();
    void ReleaseCommand(void* command);
};

class AIMaster {
public:
    int pad0[0x1b];
    CommandPool* commandHandler;
};

class CClientExoApp {
public:
    int pad0[0x6b];
    AIMaster* aiMaster;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPushEngineStructure(int a, int b);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int COMMANDSWITCHWEAPONSET(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066FA20
int ScriptCommand::COMMANDSWITCHWEAPONSET(int, int)
{
    CommandPool* pool = (CommandPool*)this;
    int value;
    if (g_pVirtualMachine->StackPopInteger(&value) == 0)
        return -639;
    AIMaster* master = g_clientExoApp->aiMaster;
    Command* cmd = master->commandHandler->New();
    Command* ref = cmd;
    CDataArrays* arr = new CDataArrays();
    arr->SetInteger(0, value);
    cmd->SetType('(');
    cmd->data = arr;
    if (g_pVirtualMachine->StackPushEngineStructure(2, (int)cmd) == 0)
        return -638;
    pool->ReleaseCommand(&ref);
    return 0;
}
