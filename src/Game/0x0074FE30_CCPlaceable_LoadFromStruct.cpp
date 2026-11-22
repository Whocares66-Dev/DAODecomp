namespace Gff4 {
class BlockRef {
public:
    unsigned short GetUInt16(int fieldId, short* defaultValue);
    int GetRawDword(unsigned int fieldId, unsigned int* defaultValue);
    bool HasField(unsigned int id);
    unsigned char GetUInt8(unsigned int fieldId, unsigned char* defaultValue);
};
}

class CCObject {
public:
    virtual void vf00();
    void LoadFromStruct(void* gff4Struct);
    void SetObjectInteractive(unsigned char value);
};

class Stub {
public:
    int pad[4];
    __declspec(noinline) void* GetAddress_0xC() { return &pad[3]; }
};

class ItemRepository {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(void* gff, int id);
};

class CCPlaceable : public CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual int LoadFromStruct(void* gffStruct);
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual int GetHealth();
    virtual void SetCurrentHealth(int value, int flag);
    virtual int GetMaxHealth();
    virtual void SetMaxHealth(int value);
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void SetPlotGiver(bool flag);
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual bool vf19C();
    virtual bool vf1A0();
    virtual bool vf1A4();
    virtual void vf1A8();

    void SetIsBodyBag(int flag);
    char pad0[0x25A - 4];
    unsigned char isPlotGiver;             // 0x25A
    char pad1[0x42C - 0x25B];
    unsigned char interactive;             // 0x42C
    char pad2[0x5E0 - 0x42D];
    int pickLock;                          // 0x5E0
    char pad3[0x5EC - 0x5E4];
    int trapDetected;                      // 0x5EC
    char pad4[0x600 - 0x5F0];
    int isBodyBag;                         // 0x600
    char pad5[0x644 - 0x604];
    int trapDetection;                     // 0x644
    int trapDisarm;                        // 0x648
    char pad6[0x658 - 0x64C];
    unsigned short state;                  // 0x658
    char pad7[0x664 - 0x65A];
    int lootableObjectId;                  // 0x664
    unsigned short bodyBagAppearanceType;  // 0x668
    char pad8[0x678 - 0x66A];
    Stub inventory;                        // 0x678
    char pad9[0x6BC - 0x688];
    int treasureRank;                      // 0x6BC
    int treasureCategory;                  // 0x6C0
    char pad10[0x6D0 - 0x6C4];
    int spawnHandled;                      // 0x6D0
};

// FUNCTION: 0x0074FE30
int CCPlaceable::LoadFromStruct(void* input)
{
    void* gffStruct;
    if (*(int*)input != 0) {
        Gff4::BlockRef* g = (Gff4::BlockRef*)input;
        spawnHandled = 1;
        state = g->GetUInt16(0x3ee4, (short*)&state);
        CCObject::LoadFromStruct(g);
        gffStruct = (void*)GetMaxHealth();
        void** vt = *(void***)this;
        int v1 = g->GetRawDword(0x3f7c, (unsigned int*)&gffStruct);
        ((void (__thiscall*)(CCPlaceable*, int))vt[0x12c / 4])(this, v1);
        gffStruct = (void*)GetHealth();
        vt = *(void***)this;
        ((void (__thiscall*)(CCPlaceable*, int, int))vt[0x124 / 4])(this, g->GetRawDword(0x3f7b, (unsigned int*)&gffStruct), 1);
        *(unsigned char*)&gffStruct = interactive;
        CCObject::SetObjectInteractive(g->GetUInt8(0x3ee6, (unsigned char*)&gffStruct) != 0);
        *(unsigned char*)&gffStruct = isBodyBag != 0;
        SetIsBodyBag(g->GetUInt8(0x40d9, (unsigned char*)&gffStruct));
        gffStruct = (void*)lootableObjectId;
        lootableObjectId = g->GetRawDword(0x40da, (unsigned int*)&gffStruct);
        if (g->HasField(0x3f7d))
            treasureRank = g->GetRawDword(0x3f7d, (unsigned int*)&treasureRank);
        if (g->HasField(0x3f82))
            pickLock = g->GetRawDword(0x3f82, (unsigned int*)&pickLock);
        if (g->HasField(0x3f7e))
            treasureCategory = g->GetRawDword(0x3f7e, (unsigned int*)&treasureCategory);
        if (g->HasField(0x3f81))
            bodyBagAppearanceType = g->GetUInt16(0x3f81, (short*)&bodyBagAppearanceType);
        if (g->HasField(0x4047)) {
            *(unsigned char*)&gffStruct = isPlotGiver;
            SetPlotGiver(g->GetUInt8(0x4047, (unsigned char*)&gffStruct) != 0);
        }
        if (g->HasField(0x3f83)) {
            *(unsigned char*)&gffStruct = (unsigned char)trapDetected;
            trapDetected = g->GetUInt8(0x3f83, (unsigned char*)&gffStruct);
        }
        if (g->HasField(0x3f84))
            trapDetection = g->GetRawDword(0x3f84, (unsigned int*)&trapDetection);
        if (g->HasField(0x3f85))
            trapDisarm = g->GetRawDword(0x3f85, (unsigned int*)&trapDisarm);
        unsigned char keep = interactive;
        void** pp = (void**)inventory.GetAddress_0xC();
        ItemRepository* repo = (ItemRepository*)*pp;
        ((void (__thiscall*)(ItemRepository*, void*, int))(*(void***)repo)[0x18 / 4])(repo, g, 0x3f5f);
        interactive = keep;
        return 1;
    }
    spawnHandled = 0;
    return 0;
}

