#include <windows.h>

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class MusicController {
public:
    void SetIntensity(float state, float delay);
};

class SoundManager {
public:
    static void* __cdecl Get();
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
