#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>



class SoundManager {
public:
    static void* Get();
};

class ScriptCommand {
public:
    int PlayOrStopMusic(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0065CFD0
int ScriptCommand::PlayOrStopMusic(int, int)
{
    ECBase::ECString s;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    SoundManager::Get();
    return 0;
}
