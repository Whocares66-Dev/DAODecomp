// Candidate for 0x0064DD40 CVirtualMachineCommands::Register.

#include "CVirtualMachineCommands.h"

// FUNCTION: 0x0064DD40
void CVirtualMachineCommands::Register(int index, void* handler, int unused)
{
    commandTable[index] = handler;
}
