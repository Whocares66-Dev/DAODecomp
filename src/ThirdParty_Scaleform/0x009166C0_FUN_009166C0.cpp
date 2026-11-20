struct FUN_009166C0_this {
    int pad0[5];
    unsigned char unk14;
    unsigned char unk15;
    char pad16[0x12];
    unsigned char* unk28;
    unsigned char* unk2C;
    int unk30;
    int unk34;
    void FUN_00916630(unsigned char*);
    void FUN_00915D20();
    void ReadNext(unsigned char*);
};

// FUNCTION: 0x009166C0
void FUN_009166C0_this::ReadNext(unsigned char* param) {
    FUN_00916630(param);
    unk15 = 0;
    if (unk2C - unk28 < 1) {
        FUN_00915D20();
    }
    unsigned char value = *(unk28 + unk34);
    ++unk28;
    param[3] = value;
}
