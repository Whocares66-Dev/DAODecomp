#include "CVirtualMachineCmdImplementer.h"  // verified class header (tools/adopt.py)
void operator delete(void* p) throw();

#include "CVirtualMachineCommands.h"

// FUNCTION: 0x00652860
CVirtualMachineCommands::~CVirtualMachineCommands() throw()
{
    if (commandTable != 0) {
        operator delete(commandTable);
        commandTable = 0;
    }
}
