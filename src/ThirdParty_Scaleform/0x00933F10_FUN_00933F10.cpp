struct State32 {
    volatile int unk0;
    volatile unsigned char unk4;
    volatile unsigned char unk5;
    unsigned char pad6[2];
    volatile float unk8;
    volatile float unkC;
    volatile float unk10;
    volatile float unk14;
    volatile float unk18;
    volatile float unk1C;
    State32();
};

// FUNCTION: 0x00933F10
State32::State32() {
    unk0 = 0;
    unk4 = 0;
    unk5 = 0;
    unkC = 0.0f;
    unk8 = 0.0f;
    unk14 = 0.0f;
    unk10 = 0.0f;
    unk1C = 0.0f;
    unk18 = 0.0f;
}
