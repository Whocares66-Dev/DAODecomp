#include "PCH/ScriptingPCH.h"
#include "CVirtualMachineCmdImplementer.h"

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
