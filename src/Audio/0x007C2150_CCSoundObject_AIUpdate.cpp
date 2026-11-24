#include "SoundManager.h"
#include "CCSoundObject.h"

// FUNCTION: 0x007C2150
void CCSoundObject::AIUpdate(float dt)
{
    if (active != 0 && playingAsked == 0 && inWorld != 0) {
        void* sm = SoundManager::Get();
        if (*(int*)((char*)sm + 0x5c) != 9) {
            Play();
        }
    }
}
