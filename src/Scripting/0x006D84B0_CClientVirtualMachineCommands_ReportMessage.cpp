// Candidate for 0x006D84B0 CClientVirtualMachineCommands::ReportMessage.

class ClientAIMaster {
public:
    void AppendCommaText(void* text);
};

class CClientExoApp {
public:
    int pad0[0xc4 / 4];
    ClientAIMaster* clientAIMaster;
};

extern CClientExoApp* g_clientExoApp;

class CVirtualMachineCmdImplementer {
public:
    virtual ~CVirtualMachineCmdImplementer() {}
    virtual void InitializeCommands() = 0;
    virtual int ExecuteCommand(int commandId, int parameterCount) = 0;
    virtual void ReportMessage(void* text) = 0;
    int selfValid;
    unsigned int selfId;
};

class CClientVirtualMachineCommands : public CVirtualMachineCmdImplementer {
public:
    virtual ~CClientVirtualMachineCommands() {}
    virtual void InitializeCommands() {}
    virtual int ExecuteCommand(int commandId, int parameterCount) { return 0; }
    virtual void ReportMessage(void* text);
    void** commandTable;
    int waitUntilTimeout;
    int waitUntilDone;
};

// FUNCTION: 0x006D84B0
void CClientVirtualMachineCommands::ReportMessage(void* text)
{
    int* t = (int*)text;
    if (t[5] != 0) {
        g_clientExoApp->clientAIMaster->AppendCommaText(text);
    }
}
