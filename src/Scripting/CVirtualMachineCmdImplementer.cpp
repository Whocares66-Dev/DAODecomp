#include "PCH/ScriptingPCH.h"
#include "CVirtualMachineCmdImplementer.h"

// Keep a construction witness so the abstract base emits its vftable and RTTI.
CVirtualMachineCmdImplementer *ConstructVirtualMachineCmdImplementer(CVirtualMachineCmdImplementer *storage)
{
    storage->CVirtualMachineCmdImplementer::CVirtualMachineCmdImplementer();
    return storage;
}

// FUNCTION: 0x005D4840
int CVirtualMachineCmdImplementer::GetWaitUntilDelay()
{
    return 500;
}

// FUNCTION: 0x005D4850
int CVirtualMachineCmdImplementer::GetWaitUntilTimeout()
{
    return 30000;
}
