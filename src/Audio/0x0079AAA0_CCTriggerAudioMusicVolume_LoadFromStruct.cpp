#include "Gff4/BlockRef.h"
#include "CCTriggerAudioMusicVolume.h"
// Candidate for 0x0079AAA0 CCTriggerAudioMusicVolume::LoadFromStruct.

namespace Gff4 {
}



// FUNCTION: 0x0079AAA0
int CCTriggerAudioMusicVolume::LoadFromStruct(void* blockRef)
{
    Gff4::BlockRef* br = (Gff4::BlockRef*)blockRef;
    if (*(int*)blockRef != 0) {
        CCTrigger::LoadFromStruct(blockRef);
        blockRef = 0;
        unk510 = br->GetRawDword(0x3ef1, (unsigned*)&blockRef);
        blockRef = 0;
        unk514 = br->GetRawDword(0x3ef2, (unsigned*)&blockRef);
        *(float*)&blockRef = 0.0f;
        unk518 = br->GetFloat(0x3ef3, *((float*)&blockRef));
        *(float*)&blockRef = 0.0f;
        unk51C = br->GetFloat(0x3ef4, *((float*)&blockRef));
        return 1;
    }
    return 0;
}
