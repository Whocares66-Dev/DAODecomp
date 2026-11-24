#include "Gff4/BlockRef.h"
#include "ECBase/ECString.h"
#include "CCTriggerAudioReverb.h"


namespace Gff4 {
}



// FUNCTION: 0x0079A9D0
int CCTriggerAudioReverb::LoadFromStruct(void* blockRef)
{
    if (*(int*)blockRef != 0) {
        CCTrigger::LoadFromStruct(blockRef);
        this->reverbString = ((Gff4::BlockRef*)blockRef)->GetStringById(0x3eec, L"");
        return 1;
    }
    return 0;
}
