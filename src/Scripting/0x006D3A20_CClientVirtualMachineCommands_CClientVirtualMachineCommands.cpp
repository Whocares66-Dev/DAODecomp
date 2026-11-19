void __cdecl FUN_004136c0(void* p) throw();

class CVirtualMachineCmdImplementer {
public:
    virtual ~CVirtualMachineCmdImplementer() {}
    virtual void InitializeCommands() = 0;
    int selfValid;
    unsigned int selfId;
};

class CClientVirtualMachineCommands : public CVirtualMachineCmdImplementer {
public:
    virtual ~CClientVirtualMachineCommands();
    virtual void InitializeCommands() {}
    void** commandTable;
    int waitUntilTimeout;
    int waitUntilDone;
};

// FUNCTION: 0x006D3A20
CClientVirtualMachineCommands::~CClientVirtualMachineCommands()
{
    if (commandTable != 0) {
        FUN_004136c0(commandTable);
        commandTable = 0;
    }
}
