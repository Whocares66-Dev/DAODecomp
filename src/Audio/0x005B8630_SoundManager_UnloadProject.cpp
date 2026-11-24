#include "SoundProjectMap.h"  // verified class header (tools/adopt.py)
#include "SoundManager.h"

// FUNCTION: 0x005B8630
unsigned char SoundManager::UnloadProject(void* name, unsigned char force)
{
    unsigned char r = 0;
    if (projects != 0) {
        r = projects->LoadProject(name, force);
    }
    return r;
}
