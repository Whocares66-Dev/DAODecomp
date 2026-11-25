#include "CVirtualMachine.h"
#include "CVirtualMachineCmdImplementer.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x00A2D240
void CVirtualMachine::SetCommandImplementer(CVirtualMachineCmdImplementer* implementer)
{
    this->implementer = implementer;
    if (implementer != 0) {
        implementer->InitializeCommands();
    }
}
