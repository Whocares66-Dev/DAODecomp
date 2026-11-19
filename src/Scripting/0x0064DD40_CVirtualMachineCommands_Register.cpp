// Candidate for 0x0064DD40 CVirtualMachineCommands::Register.

class CVirtualMachineCommands {
public:
    int pad0[3];
    void** commandTable;
    void Register(int index, void* handler, int unused);
};

// FUNCTION: 0x0064DD40
void CVirtualMachineCommands::Register(int index, void* handler, int unused)
{
    commandTable[index] = handler;
}
