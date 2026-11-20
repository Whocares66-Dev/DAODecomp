struct FUN_009DC410 {
    volatile int unk00;
    volatile int unk04;
    volatile int unk08;
    volatile int unk0C;
    volatile int unk10;
    volatile int unk14;
    volatile int unk18;
    volatile int unk1C;
    volatile int unk20;
    int pad24[3];
    volatile unsigned char unk30;
    unsigned char pad31;
    unsigned char pad32;
    unsigned char pad33;
    volatile int unk34;
    FUN_009DC410* FUN_009DC410_fn(int a, int b, int c);
};
void __fastcall FUN_009DC0B0(FUN_009DC410*);
// FUNCTION: 0x009DC410
FUN_009DC410* FUN_009DC410::FUN_009DC410_fn(int a, int b, int c) {
    unk00 = a;
    unk04 = b;
    unk08 = 0;
    unk0C = -1;
    unk14 = -1;
    unk10 = 0;
    unk18 = 0;
    unk1C = 0;
    unk20 = 0;
    unk30 = 0;
    unk34 = c;
    FUN_009DC0B0(this);
    return this;
}





