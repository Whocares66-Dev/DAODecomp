#include "CCTriggerAudioVolume.h"
// Candidate for 0x0079A600 CCTriggerAudioVolume::SaveToStruct.



// FUNCTION: 0x0079A600
void CCTriggerAudioVolume::SaveToStruct(void* blockRef)
{
    CCTriggerAudioReverb::SaveToStruct(blockRef);
    WriteSoundListToSave(blockRef);
}
