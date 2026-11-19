namespace Gff4 {
class BlockRef {
public:
    void SetUInt8(unsigned int fieldId, void* value);
    void SetInt32(unsigned int fieldId, void* value);
    void SetUInt32(unsigned int fieldId, void* value);
    bool HasField(unsigned int id);
    void SetFloat(unsigned int fieldId, float* value);
};
}

class CCObject {
public:
    void SaveToStruct(void* structBuilder);
};

class CCAreaOfEffectObject : public CCObject {
public:
    char pad0[0x468];
    float radius;
    float width;
    float length;
    char pad1[0x483 - 0x474];
    unsigned char shape;
    char pad2[0x4a4 - 0x484];
    int stationary;
    char pad3[0x4ac - 0x4a8];
    unsigned int creatorId;
    char pad4[0x4b8 - 0x4b0];
    unsigned int durationMs;
    unsigned char durationType;
    char pad5[0x4c4 - 0x4bd];
    int placeAtOwnerPending;
    char pad6[0x4cc - 0x4c8];
    int areaEffectId;
    char pad7[0x4d4 - 0x4d0];
    int abilityId;
    char pad8[0x4dc - 0x4d8];
    unsigned int flags;
    void SaveToStruct(void* saveStruct);
};

// FUNCTION: 0x007E4C70
void CCAreaOfEffectObject::SaveToStruct(void* saveStruct)
{
    Gff4::BlockRef* this_00 = (Gff4::BlockRef*)saveStruct;
    CCObject::SaveToStruct(saveStruct);
    this_00->SetInt32(0x40db, &this->areaEffectId);
    *(unsigned char*)&saveStruct = this->shape;
    this_00->SetUInt8(0x40dc, &saveStruct);
    this_00->SetFloat(0x40dd, &this->radius);
    this_00->SetFloat(0x40de, &this->width);
    this_00->SetFloat(0x40df, &this->length);
    saveStruct = (void*)this->creatorId;
    this_00->SetInt32(0x40e0, &saveStruct);
    saveStruct = (void*)this->durationMs;
    this_00->SetUInt32(0x40e1, &saveStruct);
    this_00->SetUInt8(0x40e2, &this->durationType);
    *(unsigned char*)&saveStruct = (unsigned char)this->placeAtOwnerPending;
    this_00->SetUInt8(0x40e3, &saveStruct);
    this_00->SetInt32(0x416e, &this->abilityId);
    this_00->SetInt32(0x416f, &this->flags);
    if (this_00->HasField(0x4170)) {
        *(unsigned char*)&saveStruct = (unsigned char)this->stationary;
        this_00->SetUInt8(0x4170, &saveStruct);
    }
}
