#include <windows.h>

class CDataArrays {
public:
    char pad0[0x20];
    CDataArrays();
    void SetInteger(int index, int value);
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
        current.value = handler->New();
        saved = current.value;
        CDataArrays* data = new CDataArrays();
        if (f <= 0.0f)
            f = 0.0f;
        int ms = (int)(f * 1000.0);
        data->SetInteger(0, ms);
        current.value->SetType(13);
        current.value->data = data;
    }
    if (g_pVirtualMachine->StackPushEngineStructure(2, (int)current.value) == 0) return -638;
    {
        reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&saved);
        return 0;
    }
    return -638;
}

