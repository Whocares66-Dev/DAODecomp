#include "CVirtualMachineCmdImplementer.h"  // verified class header (tools/adopt.py)
class CVirtualMachine
{
public:
    int pad0[0x1968 / 4];
    CVirtualMachineCmdImplementer* implementer;
    void SetCommandImplementer(CVirtualMachineCmdImplementer* implementer);
};

// FUNCTION: 0x00A2D240
void CVirtualMachine::SetCommandImplementer(CVirtualMachineCmdImplementer* implementer)
{
    this->implementer = implementer;
    if (implementer != 0) {
        implementer->InitializeCommands();
    }
}
