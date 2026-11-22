#include "SoundProjectMap.h"  // verified class header (tools/adopt.py)

class SoundManager {
public:
    char pad0[0x94];
    SoundProjectMap* projects;

    unsigned char UnloadProject(void* name, unsigned char force);
};

// FUNCTION: 0x005B8630
unsigned char SoundManager::UnloadProject(void* name, unsigned char force)
{
    unsigned char r = 0;
    if (projects != 0) {
        r = projects->LoadProject(name, force);
    }
    return r;
}
