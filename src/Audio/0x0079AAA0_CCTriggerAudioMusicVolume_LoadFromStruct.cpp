// Candidate for 0x0079AAA0 CCTriggerAudioMusicVolume::LoadFromStruct.

namespace Gff4 {
class BlockRef {
public:
    unsigned GetRawDword(int id, unsigned* out);
    float GetFloat(int id, float* out);
};
}

class CCTrigger {
public:
    int pad[0x510 / 4];
    bool LoadFromStruct(void* saveStruct);
};

class CCTriggerAudioMusicVolume : public CCTrigger {
public:
    int LoadFromStruct(void* blockRef);
    int unk510;
    int unk514;
    float unk518;
    float unk51C;
    unsigned char unk520;
};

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
        unk518 = br->GetFloat(0x3ef3, (float*)&blockRef);
        *(float*)&blockRef = 0.0f;
        unk51C = br->GetFloat(0x3ef4, (float*)&blockRef);
        return 1;
    }
    return 0;
}
