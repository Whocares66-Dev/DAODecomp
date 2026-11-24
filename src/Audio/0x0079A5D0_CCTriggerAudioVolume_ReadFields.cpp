#include "CCTriggerAudioVolume.h"
// Candidate for 0x0079A5D0 CCTriggerAudioVolume::ReadFields.



// FUNCTION: 0x0079A5D0
int CCTriggerAudioVolume::ReadFields(CResGFF* gff, unsigned int* gffStruct, unsigned int mode)
{
    int r = CCTriggerAudioReverb::ReadFields(gff, gffStruct, mode);
    ReadSoundList(gff, gffStruct);
    return r;
}
