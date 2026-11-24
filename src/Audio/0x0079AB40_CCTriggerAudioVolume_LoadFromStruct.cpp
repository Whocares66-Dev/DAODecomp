#include "CCTriggerAudioVolume.h"
// Candidate for 0x0079AB40 CCTriggerAudioVolume::LoadFromStruct.



// FUNCTION: 0x0079AB40
int CCTriggerAudioVolume::LoadFromStruct(void* saveStruct)
{
    if (*(void**)saveStruct != 0) {
        CCTriggerAudioReverb::LoadFromStruct(saveStruct);
        LoadSoundListFromSave(saveStruct);
        return 1;
    }
    return 0;
}
