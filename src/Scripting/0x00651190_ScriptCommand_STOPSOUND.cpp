#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



#include "SoundManager.h"



// FUNCTION: 0x00651190
int ScriptCommand::STOPSOUND(int, int)
{
    ECBase::ECString path;
    if (g_pVirtualMachine->StackPopString(&path) == 0)
        return -639;
    SoundManager::Get()->StopByPath(&path);
    return 0;
}
