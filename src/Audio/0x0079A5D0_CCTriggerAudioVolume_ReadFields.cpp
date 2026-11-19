// Candidate for 0x0079A5D0 CCTriggerAudioVolume::ReadFields.

class CCTriggerAudioReverb {
public:
    int ReadFields(void* gff, void* gffStruct, int mode);
};

class CCTriggerAudioVolume : public CCTriggerAudioReverb {
public:
    int ReadSoundList(void* gff, void* gffStruct);
    int ReadFields(void* gff, void* gffStruct, int mode);
};

// FUNCTION: 0x0079A5D0
int CCTriggerAudioVolume::ReadFields(void* gff, void* gffStruct, int mode)
{
    int r = CCTriggerAudioReverb::ReadFields(gff, gffStruct, mode);
    ReadSoundList(gff, gffStruct);
    return r;
}
