// Candidate for 0x00742D60 DeathblowParams::DeathblowParams.
#include <intrin.h>

class DeathblowParams {
public:
    DeathblowParams();
    int unk0;
    unsigned char unk4;
    char pad5[3];
    int unk8;
    int unkC;
    unsigned char unk10;
    char pad11[3];
    float unk14;
    float unk18;
    int unk1C;
    float unk20;
    float unk24;
    float unk28;
    char pad2C[4];
    unsigned char unk30;
    unsigned char unk31;
    char pad32[2];
    int unk34;
    float unk38;
};

// FUNCTION: 0x00742D60
DeathblowParams::DeathblowParams()
{
    unk14 = 0.0f;
    unk18 = 0.0f;
    unk0 = -1;
    unk4 = 0;
    _ReadWriteBarrier();
    unk8 = 0;
    _ReadWriteBarrier();
    unkC = 0;
    _ReadWriteBarrier();
    unk10 = 0;
    _ReadWriteBarrier();
    unk20 = 0.0f;
    _ReadWriteBarrier();
    unk24 = 0.0f;
    _ReadWriteBarrier();
    unk28 = 0.0f;
    _ReadWriteBarrier();
    unk30 = 0;
    _ReadWriteBarrier();
    unk38 = 0.0f;
    _ReadWriteBarrier();
    unk31 = 0;
    _ReadWriteBarrier();
    unk34 = 0;
}
