#include <intrin.h>
struct FUN_00973DE0_Type {
    int unk00, unk04, unk08;
    int pad0c;
    int unk10, unk14; volatile int unk18, unk1c, unk20, unk24, unk28, unk2c;
    int pad30[3];
    unsigned char unk3c;
    int unk40, unk44, unk48, unk4c, unk50, unk54, unk58;
    void FUN_009B0550();
    FUN_00973DE0_Type(int first, int count, int value);
};
// Forwards initialization after setting up range fields.
// FUNCTION: 0x00973DE0
FUN_00973DE0_Type::FUN_00973DE0_Type(int first, int count, int value) {
    int minusOne = -1;    unk1c = 0;
    unk24 = 0;
    unk28 = 0;
    unk2c = 0;
    _ReadWriteBarrier();
    unk18 = minusOne;
    unk20 = minusOne;
    unk3c = 0;
    unk14 = 0;
    unk10 = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk4c = 0;
    unk50 = 0;
    unk54 = 0;
    unk58 = 0;
    unk00 = first;
    unk04 = first + count * 8;
    unk08 = value;
    FUN_009B0550();
}


