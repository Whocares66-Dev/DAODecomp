#include "SoundProjectMap.h"  // verified class header (tools/adopt.py)
class SoundManager {
public:
    char pad0[0x94];
    SoundProjectMap* projects;

    unsigned char LoadProject(void* name, unsigned char precache);
};

// FUNCTION: 0x005BA220
unsigned char SoundManager::LoadProject(void* name, unsigned char precache)
{
    SoundProjectMap* p = projects;
    unsigned char result = false;
    if (p) {
        result = p->LoadProject(name, precache);
    }
    return result;
}
