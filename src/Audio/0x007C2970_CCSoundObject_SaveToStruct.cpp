namespace Gff4 {
class BlockRef {
public:
    void SetInt32(unsigned int fieldId, void* value);
    void SetStringById(unsigned int id, void* value);
    void SetFloat(unsigned int fieldId, float* value);
};
}

class CCObject {
public:
    virtual ~CCObject();
    virtual void vf04(); virtual void vf08(); virtual void vf0C(); virtual void vf10();
    virtual void vf14(); virtual void vf18(); virtual void vf1C(); virtual void vf20();
    virtual void vf24(); virtual void vf28(); virtual void vf2C(); virtual void vf30();
    virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40();
    virtual void vf44(); virtual void vf48(); virtual void vf4C(); virtual void vf50();
    virtual void SaveToStruct(void* saveStruct);
    int pad0[(0x74 - 4) / 4];
};

class CCSoundObject : public CCObject {
public:
    virtual ~CCSoundObject();
    void SaveToStruct(void* saveStruct);
    int pad1[(0xb8 - 0x74) / 4];
    int field_0xb8[(0x120 - 0xb8) / 4];
    float field_0x120;
    float field_0x124;
    float field_0x128;
    int pad2;
    float field_0x130;
    float field_0x134;
    float field_0x138;
    int pad3[(0x444 - 0x13c) / 4];
    int sound[(0x47c - 0x444) / 4];
    float volume;
    float pitch;
    int fadeInMs;
    int fadeOutMs;
    float maxDistanceMult;
    float coneInside;
    float coneOutside;
    float coneVolume;
    int priority;
    unsigned char active;
    unsigned char pad4[2];
    unsigned char occludable;
};

// FUNCTION: 0x007C2970
void CCSoundObject::SaveToStruct(void* saveStruct)
{
    Gff4::BlockRef* blk = (Gff4::BlockRef*)saveStruct;
    CCObject::SaveToStruct(saveStruct);
    blk->SetStringById(0x4204, &field_0xb8);
    saveStruct = (void*)(unsigned int)active;
    blk->SetInt32(0x4205, &saveStruct);
    blk->SetStringById(0x4206, &sound);
    blk->SetFloat(0x4207, &field_0x120);
    blk->SetFloat(0x4208, &field_0x124);
    blk->SetFloat(0x4209, &field_0x128);
    blk->SetFloat(0x420a, &field_0x130);
    blk->SetFloat(0x420b, &field_0x134);
    blk->SetFloat(0x420c, &field_0x138);
    *(float*)&saveStruct = 1.0f;
    blk->SetFloat(0x420d, (float*)&saveStruct);
    blk->SetFloat(0x420e, &volume);
    blk->SetFloat(0x420f, &pitch);
    blk->SetInt32(0x4210, &fadeInMs);
    blk->SetInt32(0x4211, &fadeOutMs);
    blk->SetFloat(0x4212, &maxDistanceMult);
    blk->SetFloat(0x4213, &coneInside);
    blk->SetFloat(0x4214, &coneOutside);
    blk->SetFloat(0x4215, &coneVolume);
    blk->SetInt32(0x4216, &priority);
    saveStruct = (void*)(unsigned int)occludable;
    blk->SetInt32(0x4217, &saveStruct);
}
