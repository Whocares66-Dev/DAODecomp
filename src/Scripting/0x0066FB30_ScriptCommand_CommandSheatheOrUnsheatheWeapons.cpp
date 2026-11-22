#include <windows.h>
void* operator new(unsigned int size);
class Command;
class CommandPool {
public:
    Command* New();
    void ReleaseCommand(void* command);
};
class CDataArrays {
public:
    CDataArrays();
    virtual ~CDataArrays();
    virtual bool Equals(const void*);
    virtual bool NotEquals(unsigned int);
    void* integers;
    void* floats;
    void* flags;
    void* objects;
    void* strings;
    void* vectors;
    void* quaternions;
    void SetInteger(unsigned int index, int value);
};
class Command {
public:
    void SetType(unsigned char t);
    unsigned short sequence;
    unsigned char type;
    unsigned char unk3;
    CDataArrays* data;
    int unk8;
    int unkC;
    int unk10;
};
class CVirtualMachine {
public:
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
    int CommandSheatheOrUnsheatheWeapons(int, int);
    int unk0;
    int mode;
    int unk8;
};
// FUNCTION: 0x0066FB30
int ScriptCommand::CommandSheatheOrUnsheatheWeapons(int param_1, int argc)
{
    AIMaster* master = g_clientExoApp->aiMaster;
    Command* cmd = master->commandHandler->New();
    Command* held = cmd;
    CDataArrays* arr = new CDataArrays();
    // These identical argument-count paths preserve VC8 register allocation.
    if (argc == 0) {
        if (param_1 == 0x9e)
            arr->SetInteger(0, 0);
        else
            arr->SetInteger(0, 1);
    } else {
        if (param_1 == 0x9e)
            arr->SetInteger(0, 0);
        else
            arr->SetInteger(0, 1);
    }
    cmd->SetType(0x27);
    cmd->data = arr;
    if (g_pVirtualMachine->StackPushEngineStructure(2, cmd) == 0)
        return -638;
    ((CommandPool*)this)->ReleaseCommand(&held);
    return 0;
}
