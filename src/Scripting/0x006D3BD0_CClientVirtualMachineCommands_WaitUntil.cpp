class ClientAIMaster {
public:
    int AddEventDeltaTime(int days, int ms, int caller, int target, int kind, void* state);
};

class CClientExoApp {
public:
    int pad0[0x31];
    ClientAIMaster* clientAIMaster;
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
    virtual void* CopyGameDefinedStructure(int structureType, void* source) { return 0; }
    virtual int SaveGameDefinedStructure(int type, void* structure, void* gff, void* gffStruct) { return 0; }
    virtual int LoadGameDefinedStructure(int type, void** out, void* reader, int fieldId) { return 0; }
    virtual int WaitFor(void* state, float seconds) { return 0; }
    virtual int WaitUntil(void* state, int delay);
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

// FUNCTION: 0x006D3BD0
int CClientVirtualMachineCommands::WaitUntil(void* state, int delay)
{
    int ms = GetWaitUntilDelay();
    int timeout = GetWaitUntilTimeout();
    if (delay >= timeout) {
        waitUntilDone = 1;
        return 1;
    } else {
        int caller = selfId;
        g_clientExoApp->clientAIMaster->AddEventDeltaTime(0, ms, caller, caller, 0x1c, state);
        waitUntilDone = 0;
        return 1;
    }
}
