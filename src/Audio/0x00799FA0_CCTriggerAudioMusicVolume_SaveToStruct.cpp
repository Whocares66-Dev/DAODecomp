#include "Gff4/BlockRef.h"
#include "CCTriggerAudioMusicVolume.h"
// Candidate for 0x00799FA0 CCTriggerAudioMusicVolume::SaveToStruct.

namespace Gff4 {
}



// FUNCTION: 0x00799FA0
void CCTriggerAudioMusicVolume::SaveToStruct(void* blockRef)
{
    CCTrigger::SaveToStruct(blockRef);
    ((Gff4::BlockRef*)blockRef)->SetInt32(0x3ef1, &this->unk510);
    ((Gff4::BlockRef*)blockRef)->SetInt32(0x3ef2, &this->unk514);
    ((Gff4::BlockRef*)blockRef)->SetFloat(0x3ef3, &this->unk518);
    ((Gff4::BlockRef*)blockRef)->SetFloat(0x3ef4, &this->unk51C);
}
