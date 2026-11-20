#include <intrin.h>
// Scaleform stand-in: resets a 0x54-byte record (state word at +0, float defaults at +0x28/+0x34/+0x38) and returns this.

struct FUN_009E3730_type {

    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int FUN_009E3610(int);
    void FUN_009E33E0(int);
    FUN_009E3730_type* FUN_009E3730(int a, int b);
};

struct FUN_009D1C70_type {
    int unk0;
    volatile int unk4;
    volatile int unk8;
    volatile int unkC;
    volatile int unk10;
    volatile int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    volatile float unk28;
    char unk2C;
    char unk2D;
    char unk2E;
    char unk2F;
    volatile char unk30;
    char unk31;
    char unk32;
    char unk33;
    volatile float unk34;
    volatile float unk38;
    FUN_009E3730_type unk3C;
    int unk4C;
    int unk50;

    FUN_009D1C70_type* FUN_009D1C70();
};

// FUNCTION: 0x009D1C70
FUN_009D1C70_type* FUN_009D1C70_type::FUN_009D1C70() {
    unk4=0; unk8=0; unkC=0; unk10=0; unk14=0; _ReadWriteBarrier(); unk18=0; unk1C=0; unk20=0;
    unk3C.FUN_009E3730(0,0);
    unk4C=0; unk50=0;
    unk28 = -4.0f;
    unk24 = 0;
    unk34 = 0.0f;
    unk30 = 0; _ReadWriteBarrier();
    unk2C = 0;
    unk38 = 0.0f;
    unk2F = 0;
    unk2D = 0;
    unk2E = 0;
    unk0 = -1;
    return this;
}







