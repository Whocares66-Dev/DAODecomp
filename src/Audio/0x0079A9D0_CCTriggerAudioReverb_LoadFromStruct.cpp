#include "ECBase/ECString.h"


namespace Gff4 {
class BlockRef {
public:
    ECBase::ECString GetStringById(unsigned int id, const ECBase::ECString& defaultValue);
};
}

class CCTrigger {
public:
    bool LoadFromStruct(void* saveStruct);
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    int pad0[0x510 / 4];
    ECBase::ECString reverbString;
    int priority;
    int LoadFromStruct(void* blockRef);
};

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
