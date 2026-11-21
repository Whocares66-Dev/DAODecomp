#include <intrin.h>
struct Receiver {
 int unk00,unk04,unk08,unk0C,unk10,unk14,unk18,unk1C,unk20,unk24,unk28,unk2C; unsigned char unk30;
 Receiver* FUN_009DC4A0(Receiver*, void*, void*);
};
struct FUN_00973DE0_Type {
 int unk00, unk04, unk08;
 int unk0C,unk10,unk14; volatile int unk18,unk1C,unk20,unk24,unk28,unk2C; int unk30,unk34,unk38; volatile unsigned char unk3C;
 int unk40, unk44, unk48, unk4C, unk50, unk54, unk58;
 void FUN_009B0550();
 FUN_00973DE0_Type(int first, int count, int value, Receiver* source, void* arg);
};
// Initializes a range and copies the supplied state.
// FUNCTION: 0x00973E40
FUN_00973DE0_Type::FUN_00973DE0_Type(int first, int count, int value, Receiver* source, void* arg) {
 int minusOne = -1;
 unk1C=0;
    unk24=0;
    unk28=0;
    unk2C=0;
 unk18=minusOne;
    unk20=minusOne;
    unk3C=0;
    unk14=0;
    unk10=0;
 unk40=0;
    unk44=0;
    unk48=0;
    unk4C=0;
    unk50=0;
    _ReadWriteBarrier();
    unk54=0;
    unk58=0;
 Receiver temp;
 Receiver* p=source->FUN_009DC4A0(&temp,arg,(void*)minusOne);
 unk0C=p->unk00;
    unk10=p->unk04;
    unk14=p->unk08;
    unk18=p->unk0C;
    unk1C=p->unk10;
    unk20=p->unk14;
    unk24=p->unk18;
    unk28=p->unk1C;
    unk2C=p->unk20;
    unk30=p->unk24;
    unk34=p->unk28;
    unk38=p->unk2C;
    unk3C=p->unk30;
 unk00=first;
    unk04=first+count*8;
    unk08=value;
 FUN_009B0550();
}

