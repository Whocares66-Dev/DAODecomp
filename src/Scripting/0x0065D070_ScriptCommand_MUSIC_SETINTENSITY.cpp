#include "CVirtualMachine.h"
#include <windows.h>
#include "SoundManager.h"

class MusicController {
public:
    void SetIntensity(float state, float delay);
};

class ScriptCommand {
public:
    int MUSIC_SETINTENSITY(int, int);
};

// FUNCTION: 0x0065D070
int ScriptCommand::MUSIC_SETINTENSITY(int, int)
{
    int state;
    if (g_pVirtualMachine->StackPopInteger(&state) == 0)
        return -639;
    void* sm = SoundManager::Get();
    MusicController* mc = *(MusicController**)((char*)sm + 0x120);
    if (mc != 0)
        mc->SetIntensity((float)state, 0.0f);
    return 0;
}
