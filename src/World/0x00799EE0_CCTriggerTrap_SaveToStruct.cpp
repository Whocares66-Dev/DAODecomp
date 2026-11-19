namespace Gff4 {
class BlockRef {
public:
    void SetUInt8(unsigned int fieldId, void* value);
    void SetInt32(unsigned int fieldId, void* value);
};
}

class CCTrigger {
public:
    void SaveToStruct(void* saveStruct);
};

class CCTriggerTrap : public CCTrigger {
public:
    int pad0[0x510 / 4];
    int trapDetectable;
    int trapDisarmable;
    int trapDetection;
    int trapDisarm;
    int unk520;
    void SaveToStruct(void* saveStruct);
};

// FUNCTION: 0x00799EE0
void CCTriggerTrap::SaveToStruct(void* saveStruct)
{
    Gff4::BlockRef* blk = (Gff4::BlockRef*)saveStruct;
    CCTrigger::SaveToStruct(saveStruct);
    *(unsigned char*)&saveStruct = (unsigned char)trapDisarmable;
    blk->SetUInt8(0x3ee8, &saveStruct);
    *(unsigned char*)&saveStruct = (unsigned char)trapDetectable;
    blk->SetUInt8(0x3ee7, &saveStruct);
    blk->SetInt32(0x3ee9, &trapDetection);
    blk->SetInt32(0x3eea, &trapDisarm);
    saveStruct = (void*)unk520;
    blk->SetInt32(0x3eeb, &saveStruct);
}
