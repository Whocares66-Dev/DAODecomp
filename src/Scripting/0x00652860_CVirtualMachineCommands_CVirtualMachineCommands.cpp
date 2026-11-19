void operator delete(void* p) throw();

class CVirtualMachineCmdImplementer {
public:
    virtual ~CVirtualMachineCmdImplementer() throw() {}
};

class CVirtualMachineCommands : public CVirtualMachineCmdImplementer {
public:
    int pad0[2];
    void** commandTable;
    virtual ~CVirtualMachineCommands() throw();
};

// FUNCTION: 0x00652860
CVirtualMachineCommands::~CVirtualMachineCommands() throw()
{
    if (commandTable != 0) {
        operator delete(commandTable);
        commandTable = 0;
    }
}
