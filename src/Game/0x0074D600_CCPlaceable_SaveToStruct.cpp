class ItemRepository;

namespace Gff4 {
class BlockRef {
public:
    void SetUInt8(unsigned int fieldId, void* value);
    void SetInt32(unsigned int fieldId, void* value);
    void SetUInt32(unsigned int fieldId, void* value);
    bool HasField(unsigned int id);
    void SetFloat(unsigned int fieldId, float* value);
    void SetUInt16(unsigned int label, unsigned short* value);
};
}

namespace SmartData {
class Attribute {
public:
    ::ItemRepository* Get();
    int unk0[4];
};
}

class ItemRepository {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void SaveItemList(void* saveStruct, unsigned int label);
};

class CCObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50();
    virtual void SaveToStruct(void* saveStruct);
};

// keeps its own CCPlaceable: C2118 negative subscript
class CCPlaceable : public CCObject {
public:
    virtual void vf58(); virtual void vf5C(); virtual void vf60(); virtual void vf64();
    virtual void vf68(); virtual void vf6C(); virtual void vf70(); virtual void vf74();
    virtual void vf78(); virtual void vf7C(); virtual void vf80(); virtual void vf84();
    virtual void vf88(); virtual void vf8C(); virtual void vf90(); virtual void vf94();
    virtual void vf98(); virtual void vf9C(); virtual void vfA0(); virtual void vfA4();
    virtual void vfA8(); virtual void vfAC(); virtual void vfB0(); virtual void vfB4();
    virtual void vfB8(); virtual void vfBC(); virtual void vfC0(); virtual void vfC4();
    virtual void vfC8(); virtual void vfCC(); virtual void vfD0(); virtual void vfD4();
    virtual void vfD8(); virtual void vfDC(); virtual void vfE0(); virtual void vfE4();
    virtual void vfE8(); virtual void vfEC(); virtual void vfF0(); virtual void vfF4();
    virtual void vfF8(); virtual void vfFC(); virtual void vf100(); virtual void vf104();
    virtual void vf108(); virtual void vf10C(); virtual void vf110(); virtual void vf114();
    virtual void vf118(); virtual void vf11C();
    virtual int GetHealth();
    virtual void SetCurrentHealth(int value, int flag);
    virtual int GetMaxHealth();
    virtual void SaveToStruct(void* saveStruct);

    char pad0[0x25A - 0x4];
    unsigned char isPlotGiver;
    char pad1[0x3C4 - 0x25B];
    int teamId;
    char pad2[0x3CC - 0x3C8];
    float interactionRadius;
    char pad3[0x42C - 0x3D0];
    unsigned char interactive;
    char pad4[0x5E0 - 0x42D];
    int pickLock;
    char pad5[0x5EC - 0x5E4];
    unsigned char trapDetected;
    char pad6[0x600 - 0x5ED];
    int isBodyBag;
    char pad7[0x644 - 0x604];
    int trapDetection;
    int trapDisarm;
    char pad8[0x658 - 0x64C];
    unsigned short state;
    char pad9[0x664 - 0x65A];
    unsigned int lootableObjectId;
    unsigned short bodyBagAppearanceType;
    char pad10[0x678 - 0x66A];
    SmartData::Attribute inventory;
    char pad11[0x6BC - 0x688];
    int treasureRank;
    int treasureCategory;
};

// FUNCTION: 0x0074D600
void CCPlaceable::SaveToStruct(void* saveStruct)
{
    Gff4::BlockRef* blk = (Gff4::BlockRef*)saveStruct;
    CCObject::SaveToStruct(saveStruct);
    saveStruct = (void*)GetMaxHealth();
    blk->SetInt32(0x3f7c, &saveStruct);
    saveStruct = (void*)GetHealth();
    blk->SetInt32(0x3f7b, &saveStruct);
    saveStruct = (void*)(unsigned int)state;
    blk->SetUInt16(0x3ee4, (unsigned short*)&saveStruct);
    *(unsigned char*)&saveStruct = interactive;
    blk->SetUInt8(0x3ee6, &saveStruct);
    *(unsigned char*)&saveStruct = isBodyBag != 0;
    blk->SetUInt8(0x40d9, &saveStruct);
    saveStruct = (void*)lootableObjectId;
    blk->SetUInt32(0x40da, &saveStruct);
    if (blk->HasField(0x3f7d)) {
        blk->SetInt32(0x3f7d, &treasureRank);
    }
    if (blk->HasField(0x3f82)) {
        blk->SetInt32(0x3f82, &pickLock);
    }
    if (blk->HasField(0x3f7e)) {
        blk->SetInt32(0x3f7e, &treasureCategory);
    }
    if (blk->HasField(0x3f81)) {
        blk->SetUInt16(0x3f81, &bodyBagAppearanceType);
    }
    if (blk->HasField(0x4047)) {
        *(unsigned char*)&saveStruct = isPlotGiver;
        blk->SetUInt8(0x4047, &saveStruct);
    }
    inventory.Get()->SaveItemList(blk, 0x3f5f);
    blk->SetInt32(0x4045, &teamId);
    if (blk->HasField(0x3f86)) {
        blk->SetFloat(0x3f86, &interactionRadius);
    }
    if (blk->HasField(0x3f83)) {
        *(unsigned char*)&saveStruct = trapDetected;
        blk->SetUInt8(0x3f83, &saveStruct);
    }
    if (blk->HasField(0x3f84)) {
        blk->SetInt32(0x3f84, &trapDetection);
    }
    if (blk->HasField(0x3f85)) {
        blk->SetInt32(0x3f85, &trapDisarm);
    }
}
