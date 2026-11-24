#include "Gff4/BlockRef.h"
#include "CCTriggerAudioReverb.h"
// Candidate for 0x0079A450 CCTriggerAudioReverb::SaveToStruct.

namespace Gff4 {
}



// FUNCTION: 0x0079A450
void CCTriggerAudioReverb::SaveToStruct(void* blockRef)
{
    CCTrigger::SaveToStruct(blockRef);
    ((Gff4::BlockRef*)blockRef)->SetStringById(0x3eec, &this->reverbString);
}
