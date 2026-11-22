// best attempt, score 4 (0 = match), GPT-6.2 Astra (Codex): NAME: 0x0066E3A0 CommandPool::ReleaseCommand cannot be right because +0x26 saves the script dispatcher receiver in EBX and +0xEB restores it to ECX for this call. ExecuteCommand at 0x0064DD60 dispatches with its 0x10-byte VM command object as this, whereas CommandPool is 0x44 bytes. The release routine fetches the actual pool from globals and tail-calls CommandPool::Release. Score 4, all 265 bytes identical, only the callee owner at relocation +0xEE differs. One address-taken Command* and a noalias declaration on the release call reproduced EBX and all stack slots. Restrict alone spilled the command. The documented static stdcall drops the ECX setup (score 243). Review ScriptCommand::ReleaseCommand as a caller-side name or folded alias.
class CVirtualMachineScript;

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
};

class Command {
public:
    void SetType(unsigned char type);
    unsigned short sequence;
    unsigned char type;
    unsigned char unk3;
    CDataArrays* data;
};

class CommandPool {
public:
    Command* New();
    __declspec(noalias) void ReleaseCommand(Command** command);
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
    int StackPopCommand(CVirtualMachineScript** script);
    int StackPushEngineStructure(int type, Command* command);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int COMMANDDOFUNCTION(int, int);

};

// FUNCTION: 0x006703C0
int ScriptCommand::COMMANDDOFUNCTION(int, int)
{
    CAIMaster* master = g_clientExoApp->aiMaster;
    CommandPool* handler = master->commandHandler;
    Command* command = 0;
    CVirtualMachineScript* script;
    if (!g_pVirtualMachine->StackPopCommand(&script))
        return -639;

    if (handler) {
        command = handler->New();
        CDataArrays* data = new CDataArrays();
        command->SetType(6);
        command->data = data;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(2, command))
        return -638;
    if (command)
        reinterpret_cast<CommandPool*>(this)->ReleaseCommand(&command);
    return 0;
}

