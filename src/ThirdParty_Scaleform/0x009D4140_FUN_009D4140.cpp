#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
struct FUN_009E3730_type {
    int unk0;
    volatile int unk4;
    volatile int unk8;
    int unkC;
    FUN_009E3730_type* FUN_009E3730(int a, int b);
};

class GFxMeshSet {
public:
    virtual ~GFxMeshSet();
    virtual GFxMeshSet* vfunction1(unsigned char flags);

    volatile float unk4;
    volatile float unk8;
    float unkC;
    float unk10;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    char pad19[3];
    int unk1C;
    volatile int unk20;
    volatile int unk24;
    int unk28;
    int unk2C;
    int unk30;
    FUN_009E3730_type data34;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;

    GFxMeshSet(float a, float b, unsigned char c, unsigned char d);
};

// Initializes the mesh set fields and its embedded data.
// FUNCTION: 0x009D4140
GFxMeshSet::GFxMeshSet(float a, float b, unsigned char c, unsigned char d)
{
    unk1C = 0;
    unk20 = 0;
    unk24 = 0;
    _ReadWriteBarrier();
    unk28 = 0;
    unk2C = 0;
    unk30 = 0;
    data34.FUN_009E3730(0, 0);
    unk44 = 0;
    unk48 = 0;
    unk4C = 0;
    unk50 = 0;
    unk54 = 0;
    unk4 = a;
    unk14 = c;
    unk8 = b;
    unk15 = 0;
    unk16 = 0;
    unkC = 1.0f;
    unk17 = 0;
    unk58 = 0;
    unk10 = 1.0f;
    unk5C = 0;
    unk60 = 0;
    unk64 = 0;
    unk18 = d;
}

