// Candidate for 0x0079AB40 CCTriggerAudioVolume::LoadFromStruct.

class CCTriggerAudioReverb {
public:
    bool LoadFromStruct(void* blockRef);
};

class CCTriggerAudioVolume : public CCTriggerAudioReverb {
public:
    void LoadSoundListFromSave(void* blockRef);
    int LoadFromStruct(void** saveStruct);
};

// FUNCTION: 0x0079AB40
int CCTriggerAudioVolume::LoadFromStruct(void** saveStruct)
{
    if (*saveStruct != 0) {
        CCTriggerAudioReverb::LoadFromStruct(saveStruct);
        LoadSoundListFromSave(saveStruct);
        return 1;
    }
    return 0;
}
