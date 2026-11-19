class CVirtualMachineCommands {
public:
    int pad0[3];
    void** commandTable;
    int ExecuteCommand(int index, int arg);
};

// FUNCTION: 0x0064DD60
int CVirtualMachineCommands::ExecuteCommand(int index, int arg)
{
    if (index < 0x35f && commandTable[index] != 0) {
        return ((int (__thiscall *)(void*, int, int))commandTable[index])(this, index, arg);
    }
    return -0x282;
}
