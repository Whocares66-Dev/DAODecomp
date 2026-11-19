namespace std {
struct wstring {
    wstring(const char* text);
    ~wstring();
};
}

class CScriptEvent {
public:
    CScriptEvent(const CScriptEvent& other);
    int pad[0x50 / 4];
};

class CGameEffect {
public:
    CGameEffect(const CGameEffect& other);
    int pad[0x7c / 4];
};

class Command {
public:
    Command* CopyFrom(const Command* source);
};

class CommandPool {
public:
    void* AllocateCommand();
};

class CSCommandHandler {
public:
    char pad0[4];
    CommandPool pool;
};

class CAIMaster {
public:
    char pad0[0x6c];
    CSCommandHandler* commandHandler;
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    CAIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachineCmdImplementer {
public:
    virtual ~CVirtualMachineCmdImplementer() {}
    virtual void InitializeCommands() = 0;
    virtual int ExecuteCommand(int commandId, int parameterCount) = 0;
    virtual void ReportMessage(void* text) = 0;
    virtual void ReportError(void* scriptName, int error) = 0;
    virtual void CreateGameDefinedStructure() = 0;
    virtual void DestroyGameDefinedStructure() = 0;
    virtual bool CompareGameDefinedStructure(int type, void* a, void* b) = 0;
    virtual void* CopyGameDefinedStructure(int structureType, void* source) = 0;
    virtual int SaveGameDefinedStructure(int type, void* structure, void* gff, void* gffStruct) = 0;
    virtual int LoadGameDefinedStructure(int type, void** out, void* reader, int fieldId) = 0;
    virtual int WaitFor(void* state, float seconds) = 0;
    virtual int WaitUntil(void* state, int delay) = 0;
    virtual int GetWaitUntilDelay() = 0;
    virtual int GetWaitUntilTimeout() = 0;
    virtual void vf3C() = 0;
    virtual void vf40() = 0;
    virtual void* GetGameDefinedStructureName(void* outText, int type) = 0;
    virtual void* GetGameDefinedStructureDisplayName(void* result, int type) = 0;
    virtual int DescribeGameDefinedStructure(int a1, int a2, int *out, int a4, int a5) = 0;
    virtual void DescribeObject(unsigned int objectId, int* status, void** outLabel, void** outValue) = 0;
    virtual int ConnectDebugger() = 0;
    virtual void DisconnectDebugger() = 0;
    virtual int SendToDebugger(void* buffer, int length) = 0;
    virtual int ReceiveFromDebugger(void* buffer, void* length) = 0;
    virtual void vf64() = 0;
    int selfValid;
    unsigned int selfId;
};

class CClientVirtualMachineCommands : public CVirtualMachineCmdImplementer {
public:
    virtual ~CClientVirtualMachineCommands() {}
    virtual void InitializeCommands() {}
    virtual int ExecuteCommand(int commandId, int parameterCount) { return 0; }
    virtual void ReportMessage(void* text) {}
    virtual void ReportError(void* scriptName, int error) {}
    virtual void CreateGameDefinedStructure() {}
    virtual void DestroyGameDefinedStructure() {}
    virtual bool CompareGameDefinedStructure(int type, void* a, void* b) { return false; }
    virtual void* CopyGameDefinedStructure(int structureType, void* source);
    virtual int SaveGameDefinedStructure(int type, void* structure, void* gff, void* gffStruct) { return 0; }
    virtual int LoadGameDefinedStructure(int type, void** out, void* reader, int fieldId) { return 0; }
    virtual int WaitFor(void* state, float seconds) { return 0; }
    virtual int WaitUntil(void* state, int delay) { return 0; }
    virtual int GetWaitUntilDelay() { return 0; }
    virtual int GetWaitUntilTimeout() { return 0; }
    virtual void vf3C() {}
    virtual void vf40() {}
    virtual void* GetGameDefinedStructureName(void* outText, int type) { return 0; }
    virtual void* GetGameDefinedStructureDisplayName(void* result, int type) { return 0; }
    virtual int DescribeGameDefinedStructure(int a1, int a2, int *out, int a4, int a5) { return 0; }
    virtual void DescribeObject(unsigned int objectId, int* status, void** outLabel, void** outValue) {}
    virtual int ConnectDebugger() { return 0; }
    virtual void DisconnectDebugger() {}
    virtual int SendToDebugger(void* buffer, int length) { return 0; }
    virtual int ReceiveFromDebugger(void* buffer, void* length) { return 0; }
    virtual void vf64() {}
    void** commandTable;
    int waitUntilTimeout;
    int waitUntilDone;
};

// FUNCTION: 0x006DBC50
void* CClientVirtualMachineCommands::CopyGameDefinedStructure(int structureType, void* source)
{
    if (structureType == 0) {
        if (source != 0) {
            return new CScriptEvent(*(CScriptEvent*)source);
        }
    }
    else if (structureType == 2) {
        if (source != 0) {
            CSCommandHandler* h = g_clientExoApp->aiMaster->commandHandler;
            if (h != 0) {
                Command* c = (Command*)h->pool.AllocateCommand();
                c->CopyFrom((const Command*)source);
                return c;
            }
        }
    }
    else {
        if (structureType != 3 && structureType != 4) {
            return (void*)((structureType != 5) - 1 & (unsigned)source);
        }
        if (source != 0) {
            return new CGameEffect(*(CGameEffect*)source);
        }
    }
    return 0;
}
