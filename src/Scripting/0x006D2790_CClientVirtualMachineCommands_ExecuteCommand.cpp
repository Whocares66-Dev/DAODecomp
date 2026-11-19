// Candidate for 0x006D2790 CClientVirtualMachineCommands::ExecuteCommand.

struct Clock {
    static unsigned __int64 Microseconds();
};

class CVirtualMachineCmdImplementer {
public:
    virtual ~CVirtualMachineCmdImplementer() {}
    virtual void InitializeCommands() = 0;
    virtual int ExecuteCommand(int commandId, int parameterCount) = 0;
    int selfValid;
    unsigned int selfId;
};

class CClientVirtualMachineCommands : public CVirtualMachineCmdImplementer {
public:
    virtual ~CClientVirtualMachineCommands() {}
    virtual void InitializeCommands() {}
    virtual int ExecuteCommand(int commandId, int parameterCount);
    void** commandTable;
    int waitUntilTimeout;
};

// FUNCTION: 0x006D2790
int CClientVirtualMachineCommands::ExecuteCommand(int commandId, int parameterCount)
{
    if (commandId < 0xac && commandTable[commandId] != 0) {
        Clock::Microseconds();
        return ((int (__thiscall *)(void*, int, int))commandTable[commandId])(this, commandId, parameterCount);
    }
    return -0x282;
}
