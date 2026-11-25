#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class SoundManager {
public:
    static SoundManager* __cdecl Get();
    void StopByPath(ECBase::ECString* path);
};

class ScriptCommand {
public:
    int STOPSOUND(int, int);
};

// FUNCTION: 0x00651190
int ScriptCommand::STOPSOUND(int, int)
{
    ECBase::ECString path;
    if (g_pVirtualMachine->StackPopString(&path) == 0)
        return -639;
    SoundManager::Get()->StopByPath(&path);
    return 0;
}
