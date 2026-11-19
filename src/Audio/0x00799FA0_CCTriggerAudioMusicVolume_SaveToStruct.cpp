// Candidate for 0x00799FA0 CCTriggerAudioMusicVolume::SaveToStruct.

namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
    void SetFloat(unsigned int fieldId, float* value);
};
}

class CCTrigger {
public:
    void SaveToStruct(void* saveStruct);
};

class CCTriggerAudioMusicVolume : public CCTrigger {
public:
    int pad0[0x510 / 4];
    int unk510;
    int unk514;
    float unk518;
    float unk51C;
    void SaveToStruct(void* blockRef);
};

// FUNCTION: 0x00799FA0
void CCTriggerAudioMusicVolume::SaveToStruct(void* blockRef)
{
    CCTrigger::SaveToStruct(blockRef);
    ((Gff4::BlockRef*)blockRef)->SetInt32(0x3ef1, &this->unk510);
    ((Gff4::BlockRef*)blockRef)->SetInt32(0x3ef2, &this->unk514);
    ((Gff4::BlockRef*)blockRef)->SetFloat(0x3ef3, &this->unk518);
    ((Gff4::BlockRef*)blockRef)->SetFloat(0x3ef4, &this->unk51C);
}
