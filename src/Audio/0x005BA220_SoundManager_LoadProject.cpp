#include "SoundProjectMap.h"  // verified class header (tools/adopt.py)
#include "SoundManager.h"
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
