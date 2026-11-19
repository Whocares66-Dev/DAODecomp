// Candidate for 0x006DA1F0 CClientVirtualMachineCommands::AddCommand.

class CommandPool {
public:
    void Release(int* item);
};

class CSCommandHandler {
public:
    char pad0[4];
    CommandPool pool;
};

class CClientAIMaster {
public:
    char pad0[0x6c];
    CSCommandHandler* commandHandler;
};

class CCObject {
public:
    int QueueCommand(int a, int b, int c);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    CClientAIMaster* aiMaster;
    CCObject* GetObjectById(unsigned int id);
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* out);
    int StackPopEngineStructure(int a, int* out);
    int StackPopInteger(int* out);
    int StackPushInteger(int value);
};

extern CClientExoApp* g_clientExoApp;
extern CVirtualMachine* g_VirtualMachine;

class CClientVirtualMachineCommands {
public:
    virtual ~CClientVirtualMachineCommands() {}
    static int __stdcall AddCommand(int a, int paramCount);
};

// FUNCTION: 0x006DA1F0
int __stdcall CClientVirtualMachineCommands::AddCommand(int a, int paramCount)
{
    int value = 0;
    int local_14 = 0;
    int local_10 = -1;
    CSCommandHandler* pCVar1 = g_clientExoApp->aiMaster->commandHandler;
    unsigned int local_c;
    int local_8;
    int local_4;

    if (g_VirtualMachine->StackPopObject(&local_c) == 0) {
        return -0x27f;
    }
    if (g_VirtualMachine->StackPopEngineStructure(2, &local_14) == 0) {
        return -0x27f;
    }
    if (g_VirtualMachine->StackPopInteger(&local_4) == 0) {
        return -0x27f;
    }
    if (g_VirtualMachine->StackPopInteger(&local_8) == 0) {
        return -0x27f;
    }
    if (paramCount > 4 && g_VirtualMachine->StackPopInteger(&local_10) == 0) {
        return -0x27f;
    }
    CCObject* obj = g_clientExoApp->GetObjectById(local_c);
    if (obj == 0 || local_14 == 0) {
        if (pCVar1 != 0 && local_14 != 0) {
            pCVar1->pool.Release(&local_14);
        }
    } else {
        *(int*)(local_14 + 0xc) = local_8;
        value = obj->QueueCommand(local_14, local_4, local_10);
    }
    return (g_VirtualMachine->StackPushInteger(value) != 0) ? 0 : -0x27e;
}
