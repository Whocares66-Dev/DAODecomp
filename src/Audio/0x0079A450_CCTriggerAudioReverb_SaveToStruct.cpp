// Candidate for 0x0079A450 CCTriggerAudioReverb::SaveToStruct.

namespace Gff4 {
class BlockRef {
public:
    void SetStringById(unsigned int id, void* value);
};
}

class CCTrigger {
public:
    void SaveToStruct(void* saveStruct);
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    int pad0[0x510 / 4];
    void* reverbString;
    void SaveToStruct(void* blockRef);
};

// FUNCTION: 0x0079A450
void CCTriggerAudioReverb::SaveToStruct(void* blockRef)
{
    CCTrigger::SaveToStruct(blockRef);
    ((Gff4::BlockRef*)blockRef)->SetStringById(0x3eec, &this->reverbString);
}
