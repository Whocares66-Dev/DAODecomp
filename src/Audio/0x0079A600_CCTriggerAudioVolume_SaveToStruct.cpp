// Candidate for 0x0079A600 CCTriggerAudioVolume::SaveToStruct.

class CCTriggerAudioReverb {
public:
    void SaveToStruct(void* blockRef);
};

class CCTriggerAudioVolume : public CCTriggerAudioReverb {
public:
    void WriteSoundListToSave(void* blockRef);
    void SaveToStruct(void* blockRef);
};

// FUNCTION: 0x0079A600
void CCTriggerAudioVolume::SaveToStruct(void* blockRef)
{
    CCTriggerAudioReverb::SaveToStruct(blockRef);
    WriteSoundListToSave(blockRef);
}
