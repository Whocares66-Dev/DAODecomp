#include <string.h>
#include "Elem16.h"  // verified class header (tools/adopt.py)

void* operator_new(unsigned int size);
void operator delete(void* p);

struct Elem12 { int a, b, c; };


class CResGFF {
public:
    virtual ~CResGFF();
    void* GetStructEntry(unsigned int* structHandle);
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    int unk18;
    int* unk1C;
    int* unk20;
    int unk24;
    int* unk28;
    int unk2C;
    int* unk30;
    int unk34;
    int* unk38;
    int unk3C;
    int* unk40;
    int unk44;
    int unk48;
    int* unk4C;
    int unk50;
    int pad5[3];
    int unk60;
    char pad6[0xac - 0x64];
    int pad7[(0xb0 - 0xac) / 4];
    int unkB0;

    void GrowBuffers();
};

// FUNCTION: 0x00A36280
void CResGFF::GrowBuffers()
{
    int* n = (int*)operator_new(0x38);
    n[2] = 0;
    n[4] = 0;
    n[6] = 0;
    n[8] = 0;
    n[10] = 0;
    n[12] = 0;
    if (unk1C != 0) {
        n[0] = unk1C[0];
        n[1] = unk1C[1];
        n[3] = unk1C[3];
        unk24 = unk1C[3] + unk4;
        n[5] = unk1C[5];
        unk2C = unk1C[5] + unk8;
        n[7] = unk1C[7];
        unk34 = unk1C[7] + unkC;
        n[9] = unk1C[9];
        unk3C = unk1C[9] + unk10;
        n[11] = unk1C[11];
        unk44 = unk1C[11] + unk14;
        n[13] = unk1C[13];
        unk50 = unk1C[13] + unk18;
    } else {
        n[0] = 0;
        n[1] = 0;
        n[3] = 0;
        unk24 = 0x6e;
        n[5] = 0;
        unk2C = 0x286;
        n[7] = 0;
        unk34 = 0x62;
        n[9] = 0;
        unk3C = 0x72c;
        n[11] = 0;
        unk44 = 0xfd4;
        n[13] = 0;
        unk50 = 0xfd4;
    }

    int* dst = (int*)new Elem12[unk24];
    if (unk20 != 0) {
        memcpy(dst, unk20, unk1C[3] * 12);
    }
    int* dst00 = (int*)new Elem12[unk2C];
    if (unk28 != 0) {
        memcpy(dst00, unk28, unk1C[5] * 12);
    }
    int* dst01 = (int*)new char[unk34][16];
    if (unk30 != 0) {
        memcpy(dst01, unk30, unk1C[7] * 16);
    }
    int* dst02 = (int*)operator_new(unk3C);
    if (unk38 != 0) {
        memcpy(dst02, unk38, unk1C[9]);
    }
    int* dst03 = (int*)operator_new(unk44);
    if (unk40 != 0) {
        memcpy(dst03, unk40, unk1C[11]);
    }
    int* dst04 = (int*)operator_new(unk50);
    if (unk4C != 0) {
        memcpy(dst04, unk4C, unk1C[13]);
    }
    if (unk60 == 0) {
        operator delete(unk4C);
        operator delete(unk40);
        operator delete(unk38);
        operator delete(unk30);
        operator delete(unk28);
        operator delete(unk20);
        operator delete(unk1C);
    }
    unk40 = dst03;
    unk38 = dst02;
    unk1C = n;
    unk4C = dst04;
    unk30 = dst01;
    unk28 = dst00;
    unk20 = dst;
}
